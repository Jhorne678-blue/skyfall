## LootPickup
## A world item that the player can interact with to pick up.
extends StaticBody3D

@export var item_data: Dictionary = {}
@export var bob_speed: float = 2.0
@export var bob_height: float = 0.2
@export var rotate_speed: float = 1.5

var base_y: float = 0.0
var time: float = 0.0


func _ready() -> void:
	base_y = global_position.y
	add_to_group("pickups")

	# Set collision to pickups layer
	collision_layer = 8  # Layer 4 (pickups)
	collision_mask = 0

	# Set visual color based on rarity
	_apply_rarity_color()


func _process(delta: float) -> void:
	time += delta
	# Bobbing animation
	global_position.y = base_y + sin(time * bob_speed) * bob_height
	# Slow rotation
	rotate_y(rotate_speed * delta)


## Called when player presses interact while looking at this pickup.
func on_interact(player: Node3D) -> void:
	if item_data.is_empty():
		queue_free()
		return

	var success := GameManager.add_to_raid_inventory(item_data)
	if success:
		# Show pickup toast via HUD
		var hud := get_tree().get_first_node_in_group("hud")
		if hud and hud.has_method("show_pickup_toast"):
			var item_name: String = item_data.get("name", "Unknown Item")
			var rarity: String = item_data.get("rarity", "common")
			hud.show_pickup_toast(item_name, rarity)
		queue_free()
	else:
		# Inventory full
		var hud := get_tree().get_first_node_in_group("hud")
		if hud and hud.has_method("show_message"):
			hud.show_message("Inventory full!")


func get_interaction_prompt() -> String:
	var item_name: String = item_data.get("name", "Item")
	return "Pick up " + item_name + " [E]"


func _apply_rarity_color() -> void:
	var rarity: String = item_data.get("rarity", "common")
	var color := ItemDatabase.get_rarity_color(rarity)
	var mesh_node := get_node_or_null("PickupMesh")
	if mesh_node and mesh_node is MeshInstance3D:
		var mat := StandardMaterial3D.new()
		mat.albedo_color = color
		mat.emission_enabled = true
		mat.emission = color * 0.3
		mesh_node.set_surface_override_material(0, mat)
