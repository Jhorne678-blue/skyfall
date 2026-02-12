## PlayerStats
## Manages player health, stamina, and derived stats from equipment.
## Attach to the Player node as a component.
class_name PlayerStats
extends Node

signal health_changed(current: float, maximum: float)
signal stamina_changed(current: float, maximum: float)
signal player_died

# Base stats
var base_max_health: float = 100.0
var base_max_stamina: float = 100.0
var base_move_speed: float = 5.0
var base_armor: float = 0.0
var base_damage: float = 5.0
var base_stamina_regen: float = 15.0

# Current values
var current_health: float = 100.0
var current_stamina: float = 100.0

# Computed stats (base + gear bonuses)
var max_health: float = 100.0
var max_stamina: float = 100.0
var move_speed: float = 5.0
var armor: float = 0.0
var damage: float = 5.0
var attack_speed: float = 1.0
var attack_range: float = 2.0
var stamina_regen: float = 15.0
var magic_power: float = 0.0
var damage_type: String = "slash"

var is_dead: bool = false


func _ready() -> void:
	recalculate_stats()


func _process(delta: float) -> void:
	if is_dead:
		return
	# Regenerate stamina
	if current_stamina < max_stamina:
		current_stamina = min(current_stamina + stamina_regen * delta, max_stamina)
		stamina_changed.emit(current_stamina, max_stamina)


## Recalculate all derived stats from base + equipped gear.
func recalculate_stats() -> void:
	max_health = base_max_health
	max_stamina = base_max_stamina
	move_speed = base_move_speed
	armor = base_armor
	damage = base_damage
	attack_speed = 1.0
	attack_range = 2.0
	stamina_regen = base_stamina_regen
	magic_power = 0.0
	damage_type = "slash"

	# Apply gear bonuses from equipped loadout
	for slot in GameManager.equipped_loadout:
		var item: Dictionary = GameManager.equipped_loadout[slot]
		if item == null:
			continue
		var stats: Dictionary = item.get("stats", {})
		max_health += stats.get("max_health_bonus", 0.0)
		armor += stats.get("armor", 0.0)
		move_speed += stats.get("move_speed_bonus", 0.0)
		stamina_regen += stats.get("stamina_regen_bonus", 0.0)
		magic_power += stats.get("magic_power", 0.0)

		# Weapon-specific stats
		if slot == "weapon":
			damage += stats.get("damage", 0.0)
			attack_speed = stats.get("attack_speed", 1.0)
			attack_range = stats.get("range", 2.0)
			if stats.has("damage_type"):
				damage_type = stats.damage_type

	# Clamp current values
	current_health = min(current_health, max_health)
	current_stamina = min(current_stamina, max_stamina)

	health_changed.emit(current_health, max_health)
	stamina_changed.emit(current_stamina, max_stamina)


## Apply damage to the player, accounting for armor.
func take_damage(amount: float) -> void:
	if is_dead:
		return
	var mitigated := amount * (1.0 - armor / (armor + 50.0))  # Diminishing returns armor formula
	current_health -= mitigated
	current_health = max(current_health, 0.0)
	health_changed.emit(current_health, max_health)

	if current_health <= 0.0:
		is_dead = true
		player_died.emit()


## Heal the player.
func heal(amount: float) -> void:
	if is_dead:
		return
	current_health = min(current_health + amount, max_health)
	health_changed.emit(current_health, max_health)


## Use stamina. Returns true if enough stamina was available.
func use_stamina(amount: float) -> bool:
	if current_stamina < amount:
		return false
	current_stamina -= amount
	stamina_changed.emit(current_stamina, max_stamina)
	return true


## Reset stats and health to full (for raid start).
func reset_for_raid() -> void:
	is_dead = false
	recalculate_stats()
	current_health = max_health
	current_stamina = max_stamina
	health_changed.emit(current_health, max_health)
	stamina_changed.emit(current_stamina, max_stamina)
