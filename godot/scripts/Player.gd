extends CharacterBody3D
## Third-person player controller.

const SPEED := 5.0
const SPRINT_SPEED := 8.0
const JUMP_VELOCITY := 4.5
const MOUSE_SENSITIVITY := 0.003
const CAMERA_DISTANCE := 4.0
const CAMERA_HEIGHT := 2.0

var gravity: float = ProjectSettings.get_setting("physics/3d/default_gravity")
var camera_rotation_x: float = 0.0
var camera_rotation_y: float = 0.0
var nearby_interactable: Node3D = null

@onready var camera_pivot: Node3D = $CameraPivot
@onready var camera: Camera3D = $CameraPivot/Camera3D
@onready var interact_label: Label3D = $InteractLabel
@onready var hud: CanvasLayer = $HUD
@onready var inventory_label: Label = $HUD/InventoryLabel


func _ready() -> void:
	Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)
	interact_label.visible = false
	_update_hud()
	GameManager.inventory_changed.connect(_update_hud)


func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventMouseMotion and Input.get_mouse_mode() == Input.MOUSE_MODE_CAPTURED:
		camera_rotation_y -= event.relative.x * MOUSE_SENSITIVITY
		camera_rotation_x -= event.relative.y * MOUSE_SENSITIVITY
		camera_rotation_x = clampf(camera_rotation_x, -1.2, 0.5)

	if event.is_action_pressed("interact") and nearby_interactable:
		if nearby_interactable.has_method("interact"):
			nearby_interactable.interact()

	if event is InputEventKey and event.pressed and event.keycode == KEY_ESCAPE:
		if Input.get_mouse_mode() == Input.MOUSE_MODE_CAPTURED:
			Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
		else:
			Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)


func _physics_process(delta: float) -> void:
	# Gravity
	if not is_on_floor():
		velocity.y -= gravity * delta

	# Jump
	if Input.is_action_just_pressed("jump") and is_on_floor():
		velocity.y = JUMP_VELOCITY

	# Movement input
	var input_dir := Input.get_vector("move_left", "move_right", "move_forward", "move_back")
	var direction := (Vector3(input_dir.x, 0, input_dir.y)).normalized()
	# Rotate direction relative to camera yaw
	direction = direction.rotated(Vector3.UP, camera_rotation_y)

	var speed := SPEED
	if Input.is_key_pressed(KEY_SHIFT):
		speed = SPRINT_SPEED

	if direction:
		velocity.x = direction.x * speed
		velocity.z = direction.z * speed
		# Rotate mesh to face movement direction
		var look_dir := Vector2(direction.x, direction.z)
		rotation.y = atan2(look_dir.x, look_dir.y)
	else:
		velocity.x = move_toward(velocity.x, 0, speed)
		velocity.z = move_toward(velocity.z, 0, speed)

	move_and_slide()

	# Update camera pivot
	camera_pivot.global_position = global_position + Vector3(0, CAMERA_HEIGHT, 0)
	camera_pivot.rotation.x = camera_rotation_x
	camera_pivot.rotation.y = camera_rotation_y


func set_nearby_interactable(node: Node3D) -> void:
	nearby_interactable = node
	if node:
		interact_label.visible = true
		interact_label.text = "[E] Interact"
	else:
		interact_label.visible = false


func _update_hud() -> void:
	if inventory_label:
		inventory_label.text = "Inventory: " + GameManager.get_inventory_display()
