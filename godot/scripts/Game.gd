extends Node3D
## Root script for the raid/game scene.

@onready var item_database: Array[Dictionary] = []


func _ready() -> void:
	_load_item_database()
	_spawn_loot()


func _load_item_database() -> void:
	var file := FileAccess.open("res://data/items.json", FileAccess.READ)
	if not file:
		push_warning("Could not load items.json")
		return
	var text := file.get_as_text()
	file.close()
	var json := JSON.new()
	if json.parse(text) != OK:
		push_warning("Failed to parse items.json")
		return
	var data = json.data
	if data is Dictionary and data.has("items") and data["items"] is Array:
		for entry in data["items"]:
			if entry is Dictionary:
				item_database.append(entry)


func _spawn_loot() -> void:
	# Spawn loot at predefined marker positions
	var markers := get_tree().get_nodes_in_group("loot_spawn")
	var loot_scene := preload("res://scenes/LootPickup.tscn")
	for marker in markers:
		if marker is Marker3D:
			var loot := loot_scene.instantiate()
			loot.global_position = marker.global_position
			# Pick a random item from the database
			if not item_database.is_empty():
				var item: Dictionary = item_database[randi() % item_database.size()]
				loot.item_name = item.get("name", "Junk")
				loot.item_value = item.get("value", 10)
				loot.item_weight = item.get("weight", 1.0)
				loot.item_rarity = item.get("rarity", "common")
			add_child(loot)
