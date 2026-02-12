extends Node
## Persistent stash that saves/loads from JSON (autoload).

const STASH_PATH := "user://stash.json"
const DEFAULT_STASH_RES := "res://data/stash.json"

var items: Array[Dictionary] = []


func _ready() -> void:
	load_stash()


func add_item(item: Dictionary) -> void:
	items.append(item)


func remove_item(index: int) -> void:
	if index >= 0 and index < items.size():
		items.remove_at(index)


func clear_stash() -> void:
	items.clear()
	save_stash()


func save_stash() -> void:
	var file := FileAccess.open(STASH_PATH, FileAccess.WRITE)
	if file:
		var data := {"items": items}
		file.store_string(JSON.stringify(data, "\t"))
		file.close()


func load_stash() -> void:
	items.clear()
	var path := STASH_PATH
	if not FileAccess.file_exists(path):
		# Fall back to bundled default
		path = DEFAULT_STASH_RES
		if not FileAccess.file_exists(path):
			return
	var file := FileAccess.open(path, FileAccess.READ)
	if not file:
		return
	var text := file.get_as_text()
	file.close()
	var json := JSON.new()
	if json.parse(text) != OK:
		return
	var data = json.data
	if data is Dictionary and data.has("items") and data["items"] is Array:
		for entry in data["items"]:
			if entry is Dictionary:
				items.append(entry)


func get_stash_display() -> String:
	if items.is_empty():
		return "Stash is empty."
	var lines: PackedStringArray = []
	for i in range(items.size()):
		var item: Dictionary = items[i]
		var name: String = item.get("name", "Unknown")
		var value: int = item.get("value", 0)
		lines.append("%d. %s (value: %d)" % [i + 1, name, value])
	return "\n".join(lines)
