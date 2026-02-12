## GameManager (Autoload Singleton)
## Controls game state, scene transitions, raid lifecycle, and persistent data flow.
extends Node

signal raid_started
signal raid_ended(result: Dictionary)
signal player_died
signal extraction_complete

enum GameState { MAIN_MENU, STASH, IN_RAID, RAID_RESULTS }

var current_state: GameState = GameState.MAIN_MENU

# Persistent player data
var stash_inventory: Array[Dictionary] = []  # Items safe in stash
var equipped_loadout: Dictionary = {
	"weapon": null,
	"offhand": null,
	"armor": null,
	"trinket": null,
}
var player_gold: int = 0
var player_xp: int = 0
var player_level: int = 1

# In-raid state
var raid_inventory: Array[Dictionary] = []  # Items picked up during raid
var raid_seed: int = 0
var raid_timer: float = 0.0
var raid_active: bool = false
var items_brought_into_raid: Array[Dictionary] = []  # Equipped items at risk

# Extraction tracking
var active_extractions: Array[String] = []
var extraction_delay: float = 240.0  # 4 minutes default

# Results
var last_raid_result: Dictionary = {}


func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	SaveSystem.load_game()


func _process(delta: float) -> void:
	if raid_active:
		raid_timer += delta


## Start a new raid with optional seed. Loads the raid scene and sets up RNG.
func start_raid(seed_override: int = -1) -> void:
	if seed_override < 0:
		raid_seed = randi()
	else:
		raid_seed = seed_override

	# Snapshot equipped items as "at risk"
	items_brought_into_raid.clear()
	for slot in equipped_loadout:
		if equipped_loadout[slot] != null:
			items_brought_into_raid.append(equipped_loadout[slot].duplicate(true))

	raid_inventory.clear()
	raid_timer = 0.0
	raid_active = true
	current_state = GameState.IN_RAID

	# Determine active extractions
	var rng := RandomNumberGenerator.new()
	rng.seed = raid_seed
	var all_extractions := ["CaveExit_A", "CaveExit_B", "GateExit_C"]
	active_extractions.clear()
	all_extractions.shuffle()
	var num_active := rng.randi_range(1, 2)
	for i in range(num_active):
		active_extractions.append(all_extractions[i])

	get_tree().change_scene_to_file("res://scenes/world/Raid.tscn")
	raid_started.emit()


## Called when player successfully extracts.
func on_extraction_success() -> void:
	raid_active = false
	current_state = GameState.RAID_RESULTS

	# Move raid inventory to stash
	var gained_items: Array[Dictionary] = []
	for item in raid_inventory:
		stash_inventory.append(item)
		gained_items.append(item)

	# Equipped items survive extraction
	last_raid_result = {
		"extracted": true,
		"items_gained": gained_items,
		"items_lost": [],
		"gold_gained": _count_gold_in(gained_items),
		"xp_gained": gained_items.size() * 10,
	}

	player_xp += last_raid_result.xp_gained
	_check_level_up()

	SaveSystem.save_game()
	extraction_complete.emit()
	_show_results()


## Called when player dies in raid.
func on_player_death() -> void:
	raid_active = false
	current_state = GameState.RAID_RESULTS

	# Lose all raid inventory
	var lost_items: Array[Dictionary] = raid_inventory.duplicate(true)

	# Lose equipped items brought into raid
	for item in items_brought_into_raid:
		lost_items.append(item)

	# Clear equipped loadout (items lost on death)
	for slot in equipped_loadout:
		equipped_loadout[slot] = null

	last_raid_result = {
		"extracted": false,
		"items_gained": [],
		"items_lost": lost_items,
		"gold_gained": 0,
		"xp_gained": 0,
	}

	SaveSystem.save_game()
	player_died.emit()
	_show_results()


## Add a picked-up item to the raid backpack.
func add_to_raid_inventory(item: Dictionary) -> bool:
	if raid_inventory.size() >= 24:  # 6x4 grid limit
		return false
	raid_inventory.append(item)
	return true


## Equip an item from stash to a loadout slot.
func equip_item(item: Dictionary, slot: String) -> void:
	if slot not in equipped_loadout:
		return
	# Unequip current item in slot back to stash
	if equipped_loadout[slot] != null:
		stash_inventory.append(equipped_loadout[slot])
	equipped_loadout[slot] = item
	# Remove from stash
	var idx := _find_item_in_array(stash_inventory, item)
	if idx >= 0:
		stash_inventory.remove_at(idx)
	SaveSystem.save_game()


## Unequip an item back to stash.
func unequip_item(slot: String) -> void:
	if slot not in equipped_loadout or equipped_loadout[slot] == null:
		return
	stash_inventory.append(equipped_loadout[slot])
	equipped_loadout[slot] = null
	SaveSystem.save_game()


## Return to main menu.
func go_to_main_menu() -> void:
	raid_active = false
	current_state = GameState.MAIN_MENU
	get_tree().change_scene_to_file("res://scenes/ui/MainMenu.tscn")


## Open stash screen.
func go_to_stash() -> void:
	current_state = GameState.STASH
	get_tree().change_scene_to_file("res://scenes/ui/StashMenu.tscn")


func _show_results() -> void:
	get_tree().change_scene_to_file("res://scenes/ui/RaidResults.tscn")


func _count_gold_in(items: Array) -> int:
	var total := 0
	for item in items:
		if item.get("type", "") == "gold":
			total += item.get("quantity", 1)
	return total


func _find_item_in_array(arr: Array, item: Dictionary) -> int:
	for i in range(arr.size()):
		if arr[i].get("id", "") == item.get("id", "") and arr[i].get("uid", -1) == item.get("uid", -1):
			return i
	return -1


func _check_level_up() -> void:
	var xp_needed := player_level * 100
	while player_xp >= xp_needed:
		player_xp -= xp_needed
		player_level += 1
		xp_needed = player_level * 100


## Generate a unique ID for item instances.
func generate_uid() -> int:
	return randi()
