extends Area3D
## A loot item that can be picked up by the player.

@export var item_name: String = "Scrap Metal"
@export var item_value: int = 50
@export var item_weight: float = 1.0
@export var item_rarity: String = "common"

@onready var mesh: MeshInstance3D = $MeshInstance3D
@onready var collision: CollisionShape3D = $CollisionShape3D

var collected := false


func _ready() -> void:
	body_entered.connect(_on_body_entered)
	body_exited.connect(_on_body_exited)
	# Bob animation
	var tween := create_tween().set_loops()
	tween.tween_property(mesh, "position:y", 0.3, 1.0).set_trans(Tween.TRANS_SINE)
	tween.tween_property(mesh, "position:y", 0.0, 1.0).set_trans(Tween.TRANS_SINE)


func _on_body_entered(body: Node3D) -> void:
	if body is CharacterBody3D and not collected:
		body.set_nearby_interactable(self)


func _on_body_exited(body: Node3D) -> void:
	if body is CharacterBody3D:
		body.set_nearby_interactable(null)


func interact() -> void:
	if collected:
		return
	collected = true
	var item := {
		"name": item_name,
		"value": item_value,
		"weight": item_weight,
		"rarity": item_rarity,
	}
	GameManager.add_to_inventory(item)
	queue_free()
