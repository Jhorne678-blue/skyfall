## ExtractionZone
## An area the player enters to extract from the raid.
## Requires holding interact for a duration; cancelled by damage or leaving.
extends Area3D

signal extraction_started
signal extraction_progress(progress: float)
signal extraction_complete
signal extraction_cancelled

@export var zone_name: String = "CaveExit_A"
@export var extract_time: float = 3.0  # Seconds to hold E
@export var activation_delay: float = 0.0  # Delay before this zone becomes active (0 = immediate)

var is_active: bool = false
var is_sealed: bool = true  # Sealed until activated
var player_inside: bool = false
var extract_progress: float = 0.0
var is_extracting: bool = false
var activation_timer: float = 0.0

@onready var zone_mesh: MeshInstance3D = $ZoneMesh
@onready var zone_label: Label3D = $ZoneLabel


func _ready() -> void:
	add_to_group("extraction_zones")
	body_entered.connect(_on_body_entered)
	body_exited.connect(_on_body_exited)

	# Check if this zone is active for the current raid
	if zone_name in GameManager.active_extractions:
		if activation_delay > 0:
			activation_timer = activation_delay
			_update_visuals()
		else:
			activate()
	else:
		is_sealed = true
		_update_visuals()


func _process(delta: float) -> void:
	# Handle delayed activation
	if not is_active and not is_sealed and activation_timer > 0:
		activation_timer -= delta
		if activation_timer <= 0:
			activate()

	# Handle extraction progress
	if is_extracting and player_inside:
		extract_progress += delta
		var pct := extract_progress / extract_time
		extraction_progress.emit(pct)

		# Update HUD
		var hud := get_tree().get_first_node_in_group("hud")
		if hud and hud.has_method("show_extraction_progress"):
			hud.show_extraction_progress(pct)

		if extract_progress >= extract_time:
			is_extracting = false
			extraction_complete.emit()
			GameManager.on_extraction_success()


func activate() -> void:
	is_active = true
	is_sealed = false
	_update_visuals()


func on_interact_hold(hold_time: float) -> void:
	if not is_active or is_sealed:
		return
	if not is_extracting:
		is_extracting = true
		extract_progress = 0.0
		extraction_started.emit()
	extract_progress = hold_time
	var pct := clamp(extract_progress / extract_time, 0.0, 1.0)
	extraction_progress.emit(pct)

	var hud := get_tree().get_first_node_in_group("hud")
	if hud and hud.has_method("show_extraction_progress"):
		hud.show_extraction_progress(pct)

	if extract_progress >= extract_time:
		is_extracting = false
		extraction_complete.emit()
		GameManager.on_extraction_success()


func on_interact_cancel() -> void:
	if is_extracting:
		is_extracting = false
		extract_progress = 0.0
		extraction_cancelled.emit()
		var hud := get_tree().get_first_node_in_group("hud")
		if hud and hud.has_method("hide_extraction_progress"):
			hud.hide_extraction_progress()


func on_interact(_player: Node3D) -> void:
	# Instant interact not used for extraction - it's hold-based
	pass


func get_interaction_prompt() -> String:
	if is_sealed:
		return zone_name + " [SEALED]"
	if not is_active:
		return zone_name + " [Activating...]"
	return "Hold E to Extract (" + str(extract_time) + "s)"


func _on_body_entered(body: Node3D) -> void:
	if body.is_in_group("player"):
		player_inside = true


func _on_body_exited(body: Node3D) -> void:
	if body.is_in_group("player"):
		player_inside = false
		on_interact_cancel()


func _update_visuals() -> void:
	if zone_mesh:
		var mat := StandardMaterial3D.new()
		mat.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
		if is_sealed:
			mat.albedo_color = Color(0.5, 0.1, 0.1, 0.3)  # Red = sealed
		elif not is_active:
			mat.albedo_color = Color(0.8, 0.6, 0.1, 0.3)  # Yellow = activating
		else:
			mat.albedo_color = Color(0.1, 0.8, 0.2, 0.3)  # Green = active
		zone_mesh.set_surface_override_material(0, mat)

	if zone_label:
		if is_sealed:
			zone_label.text = zone_name + "\n[SEALED]"
		elif not is_active:
			zone_label.text = zone_name + "\n[ACTIVATING]"
		else:
			zone_label.text = zone_name + "\n[EXTRACT HERE]"
