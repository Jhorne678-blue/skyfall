## RaidResultsUI
## End-of-raid screen showing what was gained or lost.
extends Control

@onready var title_label: Label = $VBoxContainer/TitleLabel
@onready var items_container: VBoxContainer = $VBoxContainer/ScrollContainer/ItemsContainer
@onready var summary_label: Label = $VBoxContainer/SummaryLabel
@onready var continue_button: Button = $VBoxContainer/ContinueButton


func _ready() -> void:
	Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
	continue_button.pressed.connect(_on_continue)
	_display_results()


func _display_results() -> void:
	var result := GameManager.last_raid_result
	if result.is_empty():
		title_label.text = "No Raid Data"
		return

	var extracted: bool = result.get("extracted", false)

	if extracted:
		title_label.text = "EXTRACTION SUCCESSFUL"
		title_label.add_theme_color_override("font_color", Color(0.2, 1.0, 0.3))
	else:
		title_label.text = "YOU DIED"
		title_label.add_theme_color_override("font_color", Color(1.0, 0.2, 0.2))

	# Clear items container
	for child in items_container.get_children():
		child.queue_free()

	if extracted:
		var items_gained: Array = result.get("items_gained", [])
		_add_section_header("Items Gained:")
		if items_gained.is_empty():
			_add_item_label("  No items", "common")
		else:
			for item in items_gained:
				var name_str: String = item.get("name", "Unknown")
				var qty = item.get("quantity", 1)
				if qty > 1:
					name_str += " x" + str(qty)
				_add_item_label("  + " + name_str, item.get("rarity", "common"))

		summary_label.text = "Gold: +%d | XP: +%d" % [
			result.get("gold_gained", 0),
			result.get("xp_gained", 0),
		]
	else:
		var items_lost: Array = result.get("items_lost", [])
		_add_section_header("Items Lost:")
		if items_lost.is_empty():
			_add_item_label("  Nothing lost", "common")
		else:
			for item in items_lost:
				var name_str: String = item.get("name", "Unknown")
				_add_item_label("  - " + name_str, item.get("rarity", "common"))

		summary_label.text = "All carried items have been lost."


func _add_section_header(text: String) -> void:
	var label := Label.new()
	label.text = text
	label.add_theme_font_size_override("font_size", 18)
	label.add_theme_color_override("font_color", Color(0.9, 0.9, 0.6))
	items_container.add_child(label)


func _add_item_label(text: String, rarity: String) -> void:
	var label := Label.new()
	label.text = text
	label.add_theme_color_override("font_color", ItemDatabase.get_rarity_color(rarity))
	items_container.add_child(label)


func _on_continue() -> void:
	GameManager.go_to_main_menu()
