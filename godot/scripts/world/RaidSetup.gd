## RaidSetup
## Manages the raid scene: spawns player, enemies, loot, and configures extraction zones.
extends Node3D

@export var spawn_points: Array[Marker3D] = []
@export var enemy_spawns: Array[Marker3D] = []
@export var loot_spawners: Array[Node3D] = []

var raid_rng: RandomNumberGenerator


func _ready() -> void:
	raid_rng = RandomNumberGenerator.new()
	raid_rng.seed = GameManager.raid_seed

	# Gather spawn points, enemy spawns, loot spawners from the scene tree
	_collect_markers()

	# Spawn player at random spawn point
	_spawn_player()

	# Spawn enemies
	_spawn_enemies()

	# Spawn loot
	_spawn_loot()

	# Configure extraction zones
	_setup_extractions()


func _collect_markers() -> void:
	# Collect all Marker3D nodes in the "spawn_points" group
	spawn_points.clear()
	for node in get_tree().get_nodes_in_group("spawn_points"):
		if node is Marker3D:
			spawn_points.append(node)

	enemy_spawns.clear()
	for node in get_tree().get_nodes_in_group("enemy_spawns"):
		if node is Marker3D:
			enemy_spawns.append(node)

	loot_spawners.clear()
	for node in get_tree().get_nodes_in_group("loot_spawners"):
		loot_spawners.append(node)


func _spawn_player() -> void:
	var player_scene := preload("res://scenes/entities/Player.tscn")
	var player := player_scene.instantiate()
	add_child(player)

	# Pick a random spawn point
	if spawn_points.size() > 0:
		var idx := raid_rng.randi() % spawn_points.size()
		player.global_position = spawn_points[idx].global_position
	else:
		player.global_position = Vector3(0, 1, 0)

	# Instantiate HUD
	var hud_scene := preload("res://scenes/ui/HUD.tscn")
	var hud := hud_scene.instantiate()
	add_child(hud)


func _spawn_enemies() -> void:
	var bandit_scene := preload("res://scenes/entities/Enemy_Bandit.tscn")
	for marker in enemy_spawns:
		var enemy := bandit_scene.instantiate()
		add_child(enemy)
		enemy.global_position = marker.global_position


func _spawn_loot() -> void:
	for spawner in loot_spawners:
		if spawner.has_method("spawn_loot"):
			spawner.spawn_loot(raid_rng)


func _setup_extractions() -> void:
	# Extraction zones configure themselves in _ready based on GameManager.active_extractions
	# Apply time-delayed activation for some zones
	for zone in get_tree().get_nodes_in_group("extraction_zones"):
		if zone is Area3D and zone.has_method("activate"):
			# Zones not in active_extractions remain sealed (handled by ExtractionZone._ready)
			# For active zones, optionally add a delay
			if zone.zone_name in GameManager.active_extractions:
				# 50% chance of delayed activation
				if raid_rng.randf() > 0.5:
					zone.activation_delay = GameManager.extraction_delay
					zone.is_active = false
					zone.is_sealed = false
