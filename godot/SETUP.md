# Skyfall - 3D Fantasy Extraction RPG (MVP Prototype)

## How to Open & Run

1. **Install Godot 4.2+** (or any Godot 4.x release) from https://godotengine.org/download
2. Open the Godot project manager
3. Click **"Import"** and navigate to the `godot/` folder in this repository
4. Select the `project.godot` file and click **"Import & Edit"**
5. Once the editor opens, press **F5** (or the Play button) to run the game

## Controls

| Key | Action |
|-----|--------|
| WASD | Move |
| Mouse | Look around |
| Shift | Sprint (costs stamina) |
| Space | Dodge (costs stamina) |
| LMB | Attack |
| E | Interact (pick up loot / hold to extract) |
| Tab | Toggle inventory |
| Esc | Toggle mouse capture |

## Game Loop

1. **Main Menu** - Start Raid, view Stash, or Quit
2. **Stash** - Equip gear from your stash (click items to equip)
3. **Raid** - Explore, fight bandits, collect loot
4. **Extract** - Find an active extraction zone (green), hold E for 3 seconds
5. **Results** - See what you gained/lost, return to menu

## Project Structure

```
godot/
├── project.godot          # Godot project config + input mappings
├── data/
│   ├── items.json         # All item definitions (data-driven)
│   └── loot_tables.json   # Weighted loot tables
├── scenes/
│   ├── entities/          # Player, Enemy, LootPickup, ExtractionZone
│   ├── ui/                # MainMenu, StashMenu, RaidResults, HUD
│   └── world/             # Raid map scene
└── scripts/
    ├── core/              # GameManager, SaveSystem, ItemDatabase (autoloads)
    ├── player/            # PlayerController, PlayerStats, PlayerCombat
    ├── ai/                # EnemyBandit (patrol/chase/attack FSM)
    ├── items/             # LootSpawner, LootPickup, ExtractionZone
    ├── ui/                # HUD, MainMenuUI, StashMenuUI, RaidResultsUI
    └── world/             # RaidSetup (spawns player, enemies, loot)
```

## Architecture Notes

- **Autoload singletons**: GameManager, SaveSystem, ItemDatabase
- **Data-driven items**: All items defined in `data/items.json`, never hardcoded
- **Composition over inheritance**: Player uses separate Stats/Combat/Controller nodes
- **Seeded RNG**: Raids use a seed for reproducible loot/enemy placement
- **Persistence**: Stash and loadout saved to `user://save_data.json`

## First-Time Setup Notes

- On first run, the game gives you starter items (Rusty Sword, Leather Tunic, 3x Health Potion)
- Navigation mesh may need baking: In the editor, open `Raid.tscn`, select the `NavigationRegion3D` node, and click "Bake NavigationMesh" in the toolbar
- Placeholder visuals: All entities use capsules/cubes with color-coded materials

## Known MVP Limitations

- No animations (placeholder geometry only)
- Inventory uses button-based UI (no drag-and-drop yet)
- No minimap
- Settings menu is a placeholder
- Single enemy type (Bandit)
- Health potions exist in data but consumption is not yet wired
