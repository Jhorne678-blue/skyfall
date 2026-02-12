# Skyfall - Loot Extraction Game (Godot 4.2+ / GDScript)

A third-person loot extraction game built entirely with **Godot 4.2+** and **GDScript**. Enter raids, collect valuable loot, reach the extraction zone, and build your stash.

**This is a Godot GDScript project.** No C++, no CMake, no C#, no external build tools.

## Gameplay Loop

1. Launch the game -- **MainMenu** loads
2. Click **Enter Raid** to deploy into the world
3. Move with WASD, look with mouse, jump with Space
4. Find glowing loot pickups scattered across the map
5. Walk up to a pickup and press **E** to collect it
6. Navigate to the **Extraction Zone** (marked platform at the edge of the map)
7. Press **E** in the extraction zone to extract
8. Extracted loot is saved to your persistent stash (JSON)
9. View your stash on the main menu -- it persists between sessions

## Controls

| Key | Action |
|-----|--------|
| W/A/S/D | Move |
| Mouse | Look |
| Space | Jump |
| Shift | Sprint |
| E | Interact / Pick up / Extract |
| Escape | Release / capture mouse |

## Project Structure

```
godot/
    project.godot              # Godot 4.2+ project file
    icon.svg                   # Project icon
    scenes/
        MainMenu.tscn          # Entry scene -- main menu with stash display
        Game.tscn               # Raid world with ground, light, loot spawns, extraction
        Player.tscn             # CharacterBody3D with third-person camera
        LootPickup.tscn         # Area3D loot item (bobbing box)
        ExtractionZone.tscn     # Area3D extraction platform
    scripts/
        MainMenu.gd            # Menu button logic, stash display
        Game.gd                 # Loads item database, spawns loot at markers
        Player.gd               # Third-person controller (WASD + mouse look)
        LootPickup.gd           # Pickup interaction, adds to inventory
        ExtractionZone.gd       # Extraction interaction, saves to stash
        GameManager.gd          # Autoload -- raid state, inventory
        Stash.gd                # Autoload -- persistent JSON stash
    data/
        items.json              # Item database (name, value, weight, rarity)
        stash.json              # Default empty stash
```

## How to Run

1. Install [Godot 4.2+](https://godotengine.org/download)
2. Open Godot and import the `godot/project.godot` file
3. Press **F5** (or the Play button) to run -- MainMenu.tscn is the entry scene

## Features

- **Third-person CharacterBody3D controller** with mouse-look camera, sprint, and jump
- **Loot pickups** spawned from a JSON item database with randomized items
- **Extraction zone** that saves collected loot to persistent stash
- **Stash persistence** via JSON (saved to `user://stash.json`)
- **Main menu** displaying your accumulated stash with a clear button
- **Item rarity tiers**: common, uncommon, rare, legendary

## Tech Stack

- **Engine**: Godot 4.2+ (Forward+ renderer)
- **Language**: GDScript only
- **Data**: JSON files for item definitions and stash persistence
- **No external dependencies**
