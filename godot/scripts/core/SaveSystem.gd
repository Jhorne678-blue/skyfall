## SaveSystem (Autoload Singleton)
## Handles saving and loading persistent game data to/from JSON files.
extends Node

const SAVE_PATH := "user://save_data.json"


## Save all persistent game data to disk.
func save_game() -> void:
	var data := {
		"stash_inventory": GameManager.stash_inventory,
		"equipped_loadout": _serialize_loadout(),
		"player_gold": GameManager.player_gold,
		"player_xp": GameManager.player_xp,
		"player_level": GameManager.player_level,
	}

	var file := FileAccess.open(SAVE_PATH, FileAccess.WRITE)
	if file:
		file.store_string(JSON.stringify(data, "\t"))
		file.close()
		print("[SaveSystem] Game saved.")
	else:
		push_error("[SaveSystem] Failed to save game: " + str(FileAccess.get_open_error()))


## Load persistent game data from disk.
func load_game() -> void:
	if not FileAccess.file_exists(SAVE_PATH):
		print("[SaveSystem] No save file found, starting fresh.")
		_give_starter_items()
		return

	var file := FileAccess.open(SAVE_PATH, FileAccess.READ)
	if not file:
		push_error("[SaveSystem] Failed to load save file.")
		return

	var json_string := file.get_as_text()
	file.close()

	var json := JSON.new()
	var error := json.parse(json_string)
	if error != OK:
		push_error("[SaveSystem] Failed to parse save JSON: " + json.get_error_message())
		return

	var data: Dictionary = json.data
	GameManager.stash_inventory = _ensure_array(data.get("stash_inventory", []))
	_deserialize_loadout(data.get("equipped_loadout", {}))
	GameManager.player_gold = int(data.get("player_gold", 0))
	GameManager.player_xp = int(data.get("player_xp", 0))
	GameManager.player_level = int(data.get("player_level", 1))
	print("[SaveSystem] Game loaded.")


## Delete save data and reset to defaults.
func delete_save() -> void:
	if FileAccess.file_exists(SAVE_PATH):
		DirAccess.remove_absolute(SAVE_PATH)
	GameManager.stash_inventory.clear()
	for slot in GameManager.equipped_loadout:
		GameManager.equipped_loadout[slot] = null
	GameManager.player_gold = 0
	GameManager.player_xp = 0
	GameManager.player_level = 1
	_give_starter_items()
	print("[SaveSystem] Save deleted, fresh start.")


func _serialize_loadout() -> Dictionary:
	var result := {}
	for slot in GameManager.equipped_loadout:
		result[slot] = GameManager.equipped_loadout[slot]
	return result


func _deserialize_loadout(data: Dictionary) -> void:
	for slot in GameManager.equipped_loadout:
		if slot in data and data[slot] != null:
			GameManager.equipped_loadout[slot] = data[slot]
		else:
			GameManager.equipped_loadout[slot] = null


func _ensure_array(value) -> Array:
	if value is Array:
		return value
	return []


## Give the player basic starting equipment on a fresh save.
func _give_starter_items() -> void:
	var sword := ItemDatabase.get_item("rusty_sword")
	if sword.size() > 0:
		sword["uid"] = GameManager.generate_uid()
		GameManager.stash_inventory.append(sword)

	var armor := ItemDatabase.get_item("leather_tunic")
	if armor.size() > 0:
		armor["uid"] = GameManager.generate_uid()
		GameManager.stash_inventory.append(armor)

	var potion := ItemDatabase.get_item("health_potion")
	if potion.size() > 0:
		potion["uid"] = GameManager.generate_uid()
		potion["quantity"] = 3
		GameManager.stash_inventory.append(potion)
