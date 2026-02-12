## LootSpawner
## Placed in the world; rolls from a loot table and spawns a LootPickup entity.
class_name LootSpawner
extends Node3D

@export var loot_table_name: String = "world_common"
@export var spawn_chance: float = 0.8  # 80% chance to actually spawn
@export var item_count_min: int = 1
@export var item_count_max: int = 1

var has_spawned: bool = false


## Spawn loot using the provided seeded RNG. Called by the raid setup.
func spawn_loot(rng: RandomNumberGenerator) -> void:
	if has_spawned:
		return
	has_spawned = true

	# Check spawn chance
	if rng.randf() > spawn_chance:
		return

	var count := rng.randi_range(item_count_min, item_count_max)
	for i in range(count):
		var item := ItemDatabase.roll_loot_table(loot_table_name, rng)
		if item.is_empty():
			continue

		# Set gold quantity
		if item.get("type", "") == "gold":
			item["quantity"] = rng.randi_range(5, 50)

		var pickup_scene := preload("res://scenes/entities/LootPickup.tscn")
		var pickup := pickup_scene.instantiate()
		pickup.item_data = item
		pickup.global_position = global_position + Vector3(randf_range(-0.5, 0.5), 0.3, randf_range(-0.5, 0.5))
		get_tree().current_scene.call_deferred("add_child", pickup)
