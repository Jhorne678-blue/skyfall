## PlayerController
## Third-person character controller: WASD movement, mouse camera, sprint, dodge, attack.
extends CharacterBody3D

@export var mouse_sensitivity: float = 0.002
@export var sprint_speed_multiplier: float = 1.6
@export var dodge_force: float = 12.0
@export var dodge_stamina_cost: float = 20.0
@export var dodge_duration: float = 0.25
@export var gravity: float = 20.0
@export var jump_impulse: float = 8.0

@onready var camera_pivot: Node3D = $CameraPivot
@onready var camera: Camera3D = $CameraPivot/SpringArm3D/Camera3D
@onready var spring_arm: SpringArm3D = $CameraPivot/SpringArm3D
@onready var mesh: Node3D = $PlayerMesh
@onready var player_stats: PlayerStats = $PlayerStats
@onready var player_combat: PlayerCombat = $PlayerCombat
@onready var hitbox: Area3D = $PlayerMesh/AttackHitbox
@onready var interaction_ray: RayCast3D = $PlayerMesh/InteractionRay

var is_dodging: bool = false
var dodge_timer: float = 0.0
var dodge_direction: Vector3 = Vector3.ZERO
var nearest_interactable: Node3D = null

# Interaction
var interaction_hold_time: float = 0.0
var is_holding_interact: bool = false


func _ready() -> void:
	Input.mouse_mode = Input.MOUSE_MODE_CAPTURED
	player_stats.reset_for_raid()
	player_combat.hitbox = hitbox

	if hitbox:
		hitbox.monitoring = false

	player_stats.player_died.connect(_on_player_died)


func _unhandled_input(event: InputEvent) -> void:
	# Mouse look
	if event is InputEventMouseMotion and Input.mouse_mode == Input.MOUSE_MODE_CAPTURED:
		camera_pivot.rotate_y(-event.relative.x * mouse_sensitivity)
		spring_arm.rotate_x(-event.relative.y * mouse_sensitivity)
		spring_arm.rotation.x = clamp(spring_arm.rotation.x, -1.2, 0.8)

	# Attack
	if event.is_action_pressed("attack"):
		player_combat.try_attack()

	# Inventory toggle
	if event.is_action_pressed("toggle_inventory"):
		_toggle_inventory()

	# Pause
	if event.is_action_pressed("pause"):
		_toggle_pause()


func _physics_process(delta: float) -> void:
	if player_stats.is_dead:
		return

	# Gravity
	if not is_on_floor():
		velocity.y -= gravity * delta
	elif velocity.y < 0:
		velocity.y = 0

	# Dodge movement
	if is_dodging:
		dodge_timer -= delta
		velocity.x = dodge_direction.x * dodge_force
		velocity.z = dodge_direction.z * dodge_force
		if dodge_timer <= 0.0:
			is_dodging = false
		move_and_slide()
		return

	# Input direction
	var input_dir := Vector2.ZERO
	input_dir.x = Input.get_axis("move_left", "move_right")
	input_dir.y = Input.get_axis("move_forward", "move_back")
	input_dir = input_dir.normalized()

	# Direction relative to camera
	var cam_basis := camera_pivot.global_transform.basis
	var direction := (cam_basis * Vector3(input_dir.x, 0, input_dir.y)).normalized()
	direction.y = 0

	# Speed
	var speed := player_stats.move_speed
	if Input.is_action_pressed("sprint") and input_dir.length() > 0:
		if player_stats.use_stamina(10.0 * delta):
			speed *= sprint_speed_multiplier

	# Apply movement
	if direction.length() > 0.1:
		velocity.x = direction.x * speed
		velocity.z = direction.z * speed
		# Rotate mesh to face movement direction
		var look_target := global_position + direction
		mesh.look_at(look_target, Vector3.UP)
	else:
		velocity.x = move_toward(velocity.x, 0, speed * 5.0 * delta)
		velocity.z = move_toward(velocity.z, 0, speed * 5.0 * delta)

	# Dodge
	if Input.is_action_just_pressed("dodge") and not is_dodging:
		_try_dodge(direction)

	move_and_slide()

	# Interaction detection
	_update_interaction(delta)


func _try_dodge(direction: Vector3) -> void:
	if not player_stats.use_stamina(dodge_stamina_cost):
		return
	is_dodging = true
	dodge_timer = dodge_duration
	if direction.length() > 0.1:
		dodge_direction = direction.normalized()
	else:
		dodge_direction = -mesh.global_transform.basis.z.normalized()


func _update_interaction(delta: float) -> void:
	# Find nearby interactable via raycast or area
	nearest_interactable = null
	if interaction_ray and interaction_ray.is_colliding():
		var collider := interaction_ray.get_collider()
		if collider and collider.has_method("get_interaction_prompt"):
			nearest_interactable = collider

	# Handle hold-to-interact (for extraction)
	if Input.is_action_pressed("interact") and nearest_interactable:
		if nearest_interactable.has_method("on_interact_hold"):
			is_holding_interact = true
			interaction_hold_time += delta
			nearest_interactable.on_interact_hold(interaction_hold_time)
		elif Input.is_action_just_pressed("interact"):
			if nearest_interactable.has_method("on_interact"):
				nearest_interactable.on_interact(self)
	else:
		if is_holding_interact and nearest_interactable and nearest_interactable.has_method("on_interact_cancel"):
			nearest_interactable.on_interact_cancel()
		is_holding_interact = false
		interaction_hold_time = 0.0

	# Instant interact on press for non-hold interactions
	if Input.is_action_just_pressed("interact") and nearest_interactable:
		if nearest_interactable.has_method("on_interact"):
			nearest_interactable.on_interact(self)


func _on_player_died() -> void:
	# Play death (placeholder: just stop movement)
	velocity = Vector3.ZERO
	set_physics_process(false)
	# Delay then trigger game over
	await get_tree().create_timer(2.0).timeout
	GameManager.on_player_death()


func _toggle_inventory() -> void:
	var hud := get_tree().get_first_node_in_group("hud")
	if hud and hud.has_method("toggle_inventory"):
		hud.toggle_inventory()


func _toggle_pause() -> void:
	if Input.mouse_mode == Input.MOUSE_MODE_CAPTURED:
		Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
	else:
		Input.mouse_mode = Input.MOUSE_MODE_CAPTURED


## Called by external damage sources.
func take_damage(amount: float, _damage_type: String = "slash") -> void:
	player_stats.take_damage(amount)

	# Cancel extraction if being damaged
	if is_holding_interact and nearest_interactable and nearest_interactable.has_method("on_interact_cancel"):
		nearest_interactable.on_interact_cancel()
		is_holding_interact = false
		interaction_hold_time = 0.0
