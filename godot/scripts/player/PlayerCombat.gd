## PlayerCombat
## Handles player attack logic: hit detection via Area3D, cooldowns, and damage dealing.
## Attach to the Player node as a component.
class_name PlayerCombat
extends Node

signal attack_started
signal attack_finished
signal enemy_hit(enemy: Node3D)

@export var hitbox: Area3D  # Set in editor or via code

var can_attack: bool = true
var is_attacking: bool = false
var attack_cooldown_timer: float = 0.0

@onready var stats: PlayerStats = get_parent().get_node("PlayerStats")


func _process(delta: float) -> void:
	if not can_attack:
		attack_cooldown_timer -= delta
		if attack_cooldown_timer <= 0.0:
			can_attack = true


## Attempt a light attack. Returns true if the attack was performed.
func try_attack() -> bool:
	if not can_attack or is_attacking:
		return false
	if stats.is_dead:
		return false

	is_attacking = true
	can_attack = false
	attack_cooldown_timer = 1.0 / stats.attack_speed
	attack_started.emit()

	# Enable hitbox briefly
	if hitbox:
		hitbox.monitoring = true

	# Use a timer to end the attack swing
	var swing_duration := 0.3
	await get_tree().create_timer(swing_duration).timeout

	# Check what we hit
	if hitbox:
		var bodies := hitbox.get_overlapping_bodies()
		for body in bodies:
			if body.has_method("take_damage") and body != get_parent():
				var dmg := stats.damage
				body.take_damage(dmg, stats.damage_type)
				enemy_hit.emit(body)
		hitbox.monitoring = false

	is_attacking = false
	attack_finished.emit()
	return true
