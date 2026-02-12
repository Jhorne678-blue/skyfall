extends Area3D
## Walk into this zone and press [E] to extract with your loot.

@onready var extraction_label: Label3D = $ExtractionLabel

var player_inside := false


func _ready() -> void:
	body_entered.connect(_on_body_entered)
	body_exited.connect(_on_body_exited)


func _on_body_entered(body: Node3D) -> void:
	if body is CharacterBody3D:
		player_inside = true
		body.set_nearby_interactable(self)
		if extraction_label:
			extraction_label.text = "[E] Extract"
			extraction_label.visible = true


func _on_body_exited(body: Node3D) -> void:
	if body is CharacterBody3D:
		player_inside = false
		body.set_nearby_interactable(null)
		if extraction_label:
			extraction_label.visible = false


func interact() -> void:
	if player_inside:
		GameManager.extract()
