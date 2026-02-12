extends Node
## Global game state manager (autoload).

signal loot_picked_up(item: Dictionary)
signal extraction_started
signal extraction_complete
signal inventory_changed

var inventory: Array[Dictionary] = []
var current_scene_path: String = ""
var is_in_raid: bool = false


func start_raid() -> void:
	inventory.clear()
	is_in_raid = true
	get_tree().change_scene_to_file("res://scenes/Game.tscn")


func add_to_inventory(item: Dictionary) -> void:
	inventory.append(item)
	loot_picked_up.emit(item)
	inventory_changed.emit()


func extract() -> void:
	extraction_started.emit()
	# Save looted items to persistent stash
	for item in inventory:
		Stash.add_item(item)
	Stash.save_stash()
	inventory.clear()
	is_in_raid = false
	extraction_complete.emit()
	get_tree().change_scene_to_file("res://scenes/MainMenu.tscn")


func get_inventory_display() -> String:
	if inventory.is_empty():
		return "Empty"
	var names: PackedStringArray = []
	for item in inventory:
		names.append(item.get("name", "Unknown"))
	return ", ".join(names)
