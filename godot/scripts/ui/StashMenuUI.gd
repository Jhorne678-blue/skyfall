## StashMenuUI
## Out-of-raid screen: view stash, equip loadout, prepare for next raid.
extends Control

@onready var stash_grid: GridContainer = $HSplitContainer/StashPanel/ScrollContainer/StashGrid
@onready var loadout_container: VBoxContainer = $HSplitContainer/LoadoutPanel/LoadoutContainer
@onready var back_button: Button = $BackButton
@onready var item_info_label: RichTextLabel = $HSplitContainer/LoadoutPanel/ItemInfoLabel

var selected_item: Dictionary = {}
var selected_index: int = -1


func _ready() -> void:
	Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
	back_button.pressed.connect(_on_back)
	_refresh_ui()


func _refresh_ui() -> void:
	_populate_loadout()
	_populate_stash()


func _populate_loadout() -> void:
	for child in loadout_container.get_children():
		child.queue_free()

	var header := Label.new()
	header.text = "= LOADOUT ="
	header.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	header.add_theme_font_size_override("font_size", 20)
	loadout_container.add_child(header)

	for slot in GameManager.equipped_loadout:
		var hbox := HBoxContainer.new()
		var label := Label.new()
		label.text = slot.capitalize() + ": "
		label.custom_minimum_size.x = 80
		hbox.add_child(label)

		var btn := Button.new()
		btn.custom_minimum_size = Vector2(180, 35)
		var item = GameManager.equipped_loadout[slot]
		if item:
			btn.text = item.get("name", "?")
			var rarity: String = item.get("rarity", "common")
			btn.add_theme_color_override("font_color", ItemDatabase.get_rarity_color(rarity))
			var slot_captured := slot
			btn.pressed.connect(func(): _on_unequip(slot_captured))
		else:
			btn.text = "[Empty]"
			btn.disabled = true
		hbox.add_child(btn)
		loadout_container.add_child(hbox)


func _populate_stash() -> void:
	for child in stash_grid.get_children():
		child.queue_free()

	for i in range(GameManager.stash_inventory.size()):
		var item: Dictionary = GameManager.stash_inventory[i]
		var btn := Button.new()
		btn.custom_minimum_size = Vector2(110, 50)
		var item_name: String = item.get("name", "Unknown")
		var qty = item.get("quantity", 1)
		if qty > 1:
			btn.text = item_name + "\nx" + str(qty)
		else:
			btn.text = item_name
		var rarity: String = item.get("rarity", "common")
		btn.add_theme_color_override("font_color", ItemDatabase.get_rarity_color(rarity))
		var idx := i
		btn.pressed.connect(func(): _on_stash_item_clicked(idx))
		stash_grid.add_child(btn)

	# Fill empty slots for visual grid
	var remaining := max(0, 32 - GameManager.stash_inventory.size())
	for i in range(remaining):
		var empty := Button.new()
		empty.custom_minimum_size = Vector2(110, 50)
		empty.text = ""
		empty.disabled = true
		stash_grid.add_child(empty)


func _on_stash_item_clicked(index: int) -> void:
	if index < 0 or index >= GameManager.stash_inventory.size():
		return

	var item: Dictionary = GameManager.stash_inventory[index]
	selected_item = item
	selected_index = index

	# Show item info
	if item_info_label:
		var info := "[b]%s[/b]\n" % item.get("name", "Unknown")
		info += "Type: %s\n" % item.get("type", "?")
		info += "Rarity: %s\n" % item.get("rarity", "?")
		info += item.get("description", "") + "\n\n"
		var stats: Dictionary = item.get("stats", {})
		for stat in stats:
			info += "%s: %s\n" % [stat, str(stats[stat])]
		info += "\n[i]Click to equip to matching slot[/i]"
		item_info_label.text = info

	# Try to equip to the appropriate slot
	var item_type: String = item.get("type", "")
	var target_slot := ""
	match item_type:
		"weapon":
			target_slot = "weapon"
		"offhand":
			target_slot = "offhand"
		"armor":
			target_slot = "armor"
		"trinket":
			target_slot = "trinket"

	if target_slot != "":
		GameManager.equip_item(item, target_slot)
		_refresh_ui()


func _on_unequip(slot: String) -> void:
	GameManager.unequip_item(slot)
	_refresh_ui()


func _on_back() -> void:
	SaveSystem.save_game()
	GameManager.go_to_main_menu()
