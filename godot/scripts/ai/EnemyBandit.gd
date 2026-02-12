## EnemyBandit
## Simple AI: patrol waypoints, detect player, chase, attack, return if lost.
extends CharacterBody3D

signal died(enemy: Node3D)

enum State { PATROL, CHASE, ATTACK, RETURN, DEAD }

@export var max_health: float = 50.0
@export var move_speed: float = 3.0
@export var chase_speed: float = 4.5
@export var attack_damage: float = 8.0
@export var attack_cooldown: float = 1.2
@export var attack_range: float = 2.0
@export var detection_radius: float = 12.0
@export var lose_sight_time: float = 5.0
@export var patrol_wait_time: float = 2.0
@export var loot_table: String = "enemy_bandit"
@export var drop_count_min: int = 1
@export var drop_count_max: int = 2
@export var gravity: float = 20.0

var current_health: float = 50.0
var state: State = State.PATROL
var target: Node3D = null

# Patrol
var patrol_points: Array[Vector3] = []
var current_patrol_index: int = 0
var patrol_wait_timer: float = 0.0

# Combat
var attack_timer: float = 0.0
var sight_lost_timer: float = 0.0

# Return
var home_position: Vector3 = Vector3.ZERO

@onready var nav_agent: NavigationAgent3D = $NavigationAgent3D
@onready var mesh: MeshInstance3D = $EnemyMesh
@onready var detection_area: Area3D = $DetectionArea
@onready var health_bar: Sprite3D = $HealthBar


func _ready() -> void:
	current_health = max_health
	home_position = global_position

	# Set up detection area radius
	if detection_area:
		var shape := detection_area.get_child(0) as CollisionShape3D
		if shape and shape.shape is SphereShape3D:
			(shape.shape as SphereShape3D).radius = detection_radius

	# Generate simple patrol if no waypoints set
	if patrol_points.is_empty():
		_generate_default_patrol()

	_update_health_bar()


func _physics_process(delta: float) -> void:
	if state == State.DEAD:
		return

	# Gravity
	if not is_on_floor():
		velocity.y -= gravity * delta

	attack_timer -= delta

	match state:
		State.PATROL:
			_process_patrol(delta)
		State.CHASE:
			_process_chase(delta)
		State.ATTACK:
			_process_attack(delta)
		State.RETURN:
			_process_return(delta)

	move_and_slide()


func _process_patrol(delta: float) -> void:
	# Check for player detection
	if _detect_player():
		state = State.CHASE
		sight_lost_timer = 0.0
		return

	# Wait at patrol point
	if patrol_wait_timer > 0:
		patrol_wait_timer -= delta
		velocity.x = 0
		velocity.z = 0
		return

	# Move to next patrol point
	if patrol_points.is_empty():
		return

	var target_pos := patrol_points[current_patrol_index]
	nav_agent.target_position = target_pos
	var next_pos := nav_agent.get_next_path_position()
	var direction := (next_pos - global_position).normalized()
	direction.y = 0

	velocity.x = direction.x * move_speed
	velocity.z = direction.z * move_speed

	# Face movement direction
	if direction.length() > 0.1:
		look_at(global_position + direction, Vector3.UP)

	# Check if reached patrol point
	var dist := global_position.distance_to(target_pos)
	if dist < 1.5:
		current_patrol_index = (current_patrol_index + 1) % patrol_points.size()
		patrol_wait_timer = patrol_wait_time


func _process_chase(delta: float) -> void:
	if target == null or not is_instance_valid(target):
		state = State.RETURN
		return

	var dist := global_position.distance_to(target.global_position)

	# Check if player is in attack range
	if dist <= attack_range:
		state = State.ATTACK
		velocity.x = 0
		velocity.z = 0
		return

	# Check line of sight
	if dist > detection_radius * 1.5:
		sight_lost_timer += delta
		if sight_lost_timer >= lose_sight_time:
			target = null
			state = State.RETURN
			return
	else:
		sight_lost_timer = 0.0

	# Chase
	nav_agent.target_position = target.global_position
	var next_pos := nav_agent.get_next_path_position()
	var direction := (next_pos - global_position).normalized()
	direction.y = 0

	velocity.x = direction.x * chase_speed
	velocity.z = direction.z * chase_speed

	if direction.length() > 0.1:
		look_at(global_position + direction, Vector3.UP)


func _process_attack(delta: float) -> void:
	if target == null or not is_instance_valid(target):
		state = State.RETURN
		return

	var dist := global_position.distance_to(target.global_position)

	# Face target
	var dir := (target.global_position - global_position).normalized()
	dir.y = 0
	if dir.length() > 0.1:
		look_at(global_position + dir, Vector3.UP)

	# If out of range, chase again
	if dist > attack_range * 1.3:
		state = State.CHASE
		return

	# Attack
	velocity.x = 0
	velocity.z = 0
	if attack_timer <= 0:
		_do_attack()
		attack_timer = attack_cooldown


func _process_return(delta: float) -> void:
	nav_agent.target_position = home_position
	var next_pos := nav_agent.get_next_path_position()
	var direction := (next_pos - global_position).normalized()
	direction.y = 0

	velocity.x = direction.x * move_speed
	velocity.z = direction.z * move_speed

	if direction.length() > 0.1:
		look_at(global_position + direction, Vector3.UP)

	if global_position.distance_to(home_position) < 1.5:
		state = State.PATROL
		current_patrol_index = 0

	# Still check for player while returning
	if _detect_player():
		state = State.CHASE
		sight_lost_timer = 0.0


func _do_attack() -> void:
	if target and target.has_method("take_damage"):
		target.take_damage(attack_damage, "slash")


func _detect_player() -> bool:
	if detection_area == null:
		return false
	var bodies := detection_area.get_overlapping_bodies()
	for body in bodies:
		if body.is_in_group("player"):
			target = body
			return true
	return false


## Called by player attacks or other damage sources.
func take_damage(amount: float, _damage_type: String = "slash") -> void:
	if state == State.DEAD:
		return

	current_health -= amount
	current_health = max(current_health, 0.0)
	_update_health_bar()

	# Flash red on hit
	if mesh:
		var mat := mesh.get_surface_override_material(0)
		if mat == null:
			mat = StandardMaterial3D.new()
			mesh.set_surface_override_material(0, mat)
		mat.albedo_color = Color.RED
		await get_tree().create_timer(0.1).timeout
		if is_instance_valid(self) and mat:
			mat.albedo_color = Color(0.6, 0.15, 0.15)

	# Aggro on damage
	if state == State.PATROL or state == State.RETURN:
		_detect_player()
		if target:
			state = State.CHASE

	if current_health <= 0:
		_die()


func _die() -> void:
	state = State.DEAD
	velocity = Vector3.ZERO
	set_physics_process(false)

	# Drop loot
	_drop_loot()

	died.emit(self)

	# Remove after delay
	await get_tree().create_timer(3.0).timeout
	if is_instance_valid(self):
		queue_free()


func _drop_loot() -> void:
	var rng := RandomNumberGenerator.new()
	rng.randomize()
	var count := rng.randi_range(drop_count_min, drop_count_max)

	for i in range(count):
		var item := ItemDatabase.roll_loot_table(loot_table, rng)
		if item.is_empty():
			continue
		# Spawn a LootPickup at this position
		var pickup_scene := preload("res://scenes/entities/LootPickup.tscn")
		var pickup := pickup_scene.instantiate()
		pickup.item_data = item
		pickup.global_position = global_position + Vector3(randf_range(-1, 1), 0.5, randf_range(-1, 1))
		get_tree().current_scene.add_child(pickup)


func _generate_default_patrol() -> void:
	# Create a simple square patrol around the spawn position
	var offset := 5.0
	patrol_points = [
		home_position + Vector3(offset, 0, 0),
		home_position + Vector3(offset, 0, offset),
		home_position + Vector3(0, 0, offset),
		home_position,
	]


func _update_health_bar() -> void:
	if health_bar == null:
		return
	# Scale the health bar based on health percentage
	var pct := current_health / max_health
	health_bar.visible = pct < 1.0
	# We'll use scale to show health - the bar is a simple sprite
	health_bar.scale.x = pct


func get_interaction_prompt() -> String:
	return ""  # Enemies aren't interactable
