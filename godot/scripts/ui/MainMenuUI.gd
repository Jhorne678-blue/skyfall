## MainMenuUI
## Main menu with Start Raid, Stash, Settings, and Quit options.
extends Control

@onready var start_button: Button = $VBoxContainer/StartRaidButton
@onready var stash_button: Button = $VBoxContainer/StashButton
@onready var settings_button: Button = $VBoxContainer/SettingsButton
@onready var quit_button: Button = $VBoxContainer/QuitButton
@onready var title_label: Label = $TitleLabel
@onready var player_info_label: Label = $PlayerInfoLabel


func _ready() -> void:
	Input.mouse_mode = Input.MOUSE_MODE_VISIBLE

	start_button.pressed.connect(_on_start_raid)
	stash_button.pressed.connect(_on_stash)
	settings_button.pressed.connect(_on_settings)
	quit_button.pressed.connect(_on_quit)

	_update_player_info()


func _on_start_raid() -> void:
	GameManager.start_raid()


func _on_stash() -> void:
	GameManager.go_to_stash()


func _on_settings() -> void:
	# Placeholder: settings not implemented in MVP
	pass


func _on_quit() -> void:
	SaveSystem.save_game()
	get_tree().quit()


func _update_player_info() -> void:
	if player_info_label:
		player_info_label.text = "Level %d | XP: %d | Gold: %d | Stash: %d items" % [
			GameManager.player_level,
			GameManager.player_xp,
			GameManager.player_gold,
			GameManager.stash_inventory.size(),
		]
