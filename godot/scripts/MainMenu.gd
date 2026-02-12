extends Control
## Main menu UI logic.

@onready var stash_label: Label = %StashLabel


func _ready() -> void:
	stash_label.text = Stash.get_stash_display()


func _on_play_button_pressed() -> void:
	GameManager.start_raid()


func _on_quit_button_pressed() -> void:
	get_tree().quit()


func _on_clear_stash_button_pressed() -> void:
	Stash.clear_stash()
	stash_label.text = Stash.get_stash_display()
