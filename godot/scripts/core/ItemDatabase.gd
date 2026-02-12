## ItemDatabase (Autoload Singleton)
## Loads item definitions from JSON and provides lookup, loot table rolling, etc.
extends Node

var items: Dictionary = {}       # id -> item definition
var loot_tables: Dictionary = {} # table_name -> Array of {item_id, weight}

const ITEMS_PATH := "res://data/items.json"
const LOOT_TABLES_PATH := "res://data/loot_tables.json"


func _ready() -> void:
	_load_items()
	_load_loot_tables()


## Get a copy of an item definition by ID. Returns empty dict if not found.
func get_item(item_id: String) -> Dictionary:
	if item_id in items:
		return items[item_id].duplicate(true)
	push_warning("[ItemDatabase] Item not found: " + item_id)
	return {}


## Create an item instance with a unique ID.
func create_item_instance(item_id: String) -> Dictionary:
	var item := get_item(item_id)
	if item.size() > 0:
		item["uid"] = GameManager.generate_uid()
	return item


## Roll a loot table and return an item instance. Uses provided RNG for seeded results.
func roll_loot_table(table_name: String, rng: RandomNumberGenerator) -> Dictionary:
	if table_name not in loot_tables:
		push_warning("[ItemDatabase] Loot table not found: " + table_name)
		return {}

	var table: Array = loot_tables[table_name]
	if table.is_empty():
		return {}

	# Calculate total weight
	var total_weight := 0.0
	for entry in table:
		total_weight += float(entry.get("weight", 1))

	# Roll
	var roll := rng.randf() * total_weight
	var cumulative := 0.0
	for entry in table:
		cumulative += float(entry.get("weight", 1))
		if roll <= cumulative:
			return create_item_instance(entry.get("item_id", ""))

	# Fallback: return last entry
	return create_item_instance(table[-1].get("item_id", ""))


## Get the stat modifiers for an item (for equipping).
func get_stat_modifiers(item: Dictionary) -> Dictionary:
	return item.get("stats", {})


## Get color for rarity display.
func get_rarity_color(rarity: String) -> Color:
	match rarity:
		"common": return Color(0.7, 0.7, 0.7)
		"uncommon": return Color(0.2, 0.8, 0.2)
		"rare": return Color(0.2, 0.4, 1.0)
		"epic": return Color(0.6, 0.2, 0.9)
		"legendary": return Color(1.0, 0.6, 0.0)
		_: return Color.WHITE


func _load_items() -> void:
	var file := FileAccess.open(ITEMS_PATH, FileAccess.READ)
	if not file:
		push_error("[ItemDatabase] Failed to load items from: " + ITEMS_PATH)
		return

	var json := JSON.new()
	var error := json.parse(file.get_as_text())
	file.close()

	if error != OK:
		push_error("[ItemDatabase] JSON parse error in items: " + json.get_error_message())
		return

	var data: Dictionary = json.data
	for item_id in data:
		var item: Dictionary = data[item_id]
		item["id"] = item_id
		items[item_id] = item

	print("[ItemDatabase] Loaded %d items." % items.size())


func _load_loot_tables() -> void:
	var file := FileAccess.open(LOOT_TABLES_PATH, FileAccess.READ)
	if not file:
		push_error("[ItemDatabase] Failed to load loot tables from: " + LOOT_TABLES_PATH)
		return

	var json := JSON.new()
	var error := json.parse(file.get_as_text())
	file.close()

	if error != OK:
		push_error("[ItemDatabase] JSON parse error in loot tables: " + json.get_error_message())
		return

	loot_tables = json.data
	print("[ItemDatabase] Loaded %d loot tables." % loot_tables.size())
