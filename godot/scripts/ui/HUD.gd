## HUD
## In-raid heads-up display: health bar, stamina bar, interaction prompts,
## extraction progress, pickup toasts, and inventory panel toggle.
extends CanvasLayer

@onready var health_bar: ProgressBar = $MarginContainer/VBoxContainer/HealthBar
@onready var stamina_bar: ProgressBar = $MarginContainer/VBoxContainer/StaminaBar
@onready var interaction_label: Label = $InteractionPrompt
@onready var extraction_bar: ProgressBar = $ExtractionBar
@onready var toast_container: VBoxContainer = $ToastContainer
@onready var message_label: Label = $MessageLabel
@onready var inventory_panel: Control = $InventoryPanel
@onready var raid_timer_label: Label = $RaidTimerLabel

var message_timer: float = 0.0


func _ready() -> void:
	add_to_group("hud")
	if extraction_bar:
		extraction_bar.visible = false
	if message_label:
		message_label.visible = false
	if inventory_panel:
		inventory_panel.visible = false

	# Connect to player stats
	_connect_player_stats()


func _process(delta: float) -> void:
	# Update interaction prompt
	_update_interaction_prompt()

	# Message fade
	if message_label and message_label.visible:
		message_timer -= delta
		if message_timer <= 0:
			message_label.visible = false

	# Raid timer
	if raid_timer_label and GameManager.raid_active:
		var elapsed := GameManager.raid_timer
		var minutes := int(elapsed) / 60
		var seconds := int(elapsed) % 60
		raid_timer_label.text = "%02d:%02d" % [minutes, seconds]


func _connect_player_stats() -> void:
	# Deferred connection since player may not be ready yet
	await get_tree().process_frame
	var player := get_tree().get_first_node_in_group("player")
	if player:
		var stats := player.get_node_or_null("PlayerStats") as PlayerStats
		if stats:
			stats.health_changed.connect(_on_health_changed)
			stats.stamina_changed.connect(_on_stamina_changed)
			_on_health_changed(stats.current_health, stats.max_health)
			_on_stamina_changed(stats.current_stamina, stats.max_stamina)


func _on_health_changed(current: float, maximum: float) -> void:
	if health_bar:
		health_bar.max_value = maximum
		health_bar.value = current


func _on_stamina_changed(current: float, maximum: float) -> void:
	if stamina_bar:
		stamina_bar.max_value = maximum
		stamina_bar.value = current


func _update_interaction_prompt() -> void:
	if not interaction_label:
		return
	var player := get_tree().get_first_node_in_group("player")
	if player and player.has_method("get") and "nearest_interactable" in player:
		var interactable = player.nearest_interactable
		if interactable and interactable.has_method("get_interaction_prompt"):
			var prompt: String = interactable.get_interaction_prompt()
			if prompt != "":
				interaction_label.text = prompt
				interaction_label.visible = true
				return
	interaction_label.visible = false


## Show the extraction progress bar.
func show_extraction_progress(progress: float) -> void:
	if extraction_bar:
		extraction_bar.visible = true
		extraction_bar.value = progress * 100.0


## Hide the extraction progress bar.
func hide_extraction_progress() -> void:
	if extraction_bar:
		extraction_bar.visible = false
		extraction_bar.value = 0


## Show a pickup notification toast.
func show_pickup_toast(item_name: String, rarity: String) -> void:
	if not toast_container:
		return
	var toast := Label.new()
	toast.text = "+ " + item_name
	toast.add_theme_color_override("font_color", ItemDatabase.get_rarity_color(rarity))
	toast.add_theme_font_size_override("font_size", 18)
	toast_container.add_child(toast)

	# Fade out and remove after 2 seconds
	var tween := create_tween()
	tween.tween_interval(1.5)
	tween.tween_property(toast, "modulate:a", 0.0, 0.5)
	tween.tween_callback(toast.queue_free)


## Show a temporary message on screen.
func show_message(text: String, duration: float = 2.0) -> void:
	if message_label:
		message_label.text = text
		message_label.visible = true
		message_timer = duration


## Toggle the inventory panel.
func toggle_inventory() -> void:
	if inventory_panel:
		inventory_panel.visible = not inventory_panel.visible
		if inventory_panel.visible:
			Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
			_populate_inventory()
		else:
			Input.mouse_mode = Input.MOUSE_MODE_CAPTURED


func _populate_inventory() -> void:
	# Clear existing items
	var grid := inventory_panel.get_node_or_null("ScrollContainer/GridContainer")
	if not grid:
		return
	for child in grid.get_children():
		child.queue_free()

	# Equipment slots
	var equip_container := inventory_panel.get_node_or_null("EquipmentSlots")
	if equip_container:
		for child in equip_container.get_children():
			child.queue_free()
		for slot in GameManager.equipped_loadout:
			var item = GameManager.equipped_loadout[slot]
			var btn := Button.new()
			btn.custom_minimum_size = Vector2(120, 40)
			if item:
				btn.text = slot.capitalize() + ": " + item.get("name", "?")
				var rarity: String = item.get("rarity", "common")
				btn.add_theme_color_override("font_color", ItemDatabase.get_rarity_color(rarity))
			else:
				btn.text = slot.capitalize() + ": [Empty]"
			equip_container.add_child(btn)

	# Raid inventory (backpack)
	for item in GameManager.raid_inventory:
		var btn := Button.new()
		btn.custom_minimum_size = Vector2(100, 40)
		var item_name: String = item.get("name", "Unknown")
		var qty = item.get("quantity", 1)
		if qty > 1:
			btn.text = item_name + " x" + str(qty)
		else:
			btn.text = item_name
		var rarity: String = item.get("rarity", "common")
		btn.add_theme_color_override("font_color", ItemDatabase.get_rarity_color(rarity))
		btn.tooltip_text = item.get("description", "")
		grid.add_child(btn)
