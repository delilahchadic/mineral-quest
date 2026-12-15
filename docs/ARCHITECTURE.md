# Content and Registry System

## Overview

Mineral Quest uses a registry-driven architecture for loading game content.

Structured game data is stored primarily in CSV files under `data/tables/`. During initialization, the registry loader reads these files and uses dedicated row-parsing functions to populate the corresponding runtime registries.

The general loading pattern is:

```c
LoadRegistry("data/tables/item.csv", ParseItemRow);
```

`LoadRegistry` provides the shared loading mechanism, while the parser supplied for each registry interprets its individual row format.

## Registry Initialization

`InitRegistries()` serves as the central initialization point for registries and several shared game assets.

The currently observed initialization includes:

### Entity and content registries

| Content | Data source |
|---|---|
| Items | `data/tables/item.csv` |
| Characters | `data/tables/characters.csv` |
| Plants | `data/tables/plants.csv` |
| Portals | `data/tables/portals.csv` |
| Enemies | `data/tables/enemies.csv` |
| Projectiles | `data/tables/projectiles.csv` |
| Recipes | `data/tables/recipes.csv` |
| VHS | `data/tables/vhs.csv` |
| Worlds | `data/tables/worlds.csv` |
| Accessories | `data/tables/accesories.csv` |
| Dialogue | `data/tables/dialog.csv` |
| Sprite overrides | `data/tables/sprite_override.csv` |
| Nodes | `data/tables/nodes.csv` |
| Exchanges | `data/tables/exchanges.csv` |
| Node inventory | `data/tables/node_inventory.csv` |
| Commands | `data/tables/commands.csv` |
| Tarot | `data/tables/tarot.csv` |
| Mineral statistics | `data/tables/mineral_stats.csv` |

### Direct asset loading

Some assets are loaded directly through raylib during registry initialization:

- Portal crystal sprite
- Portal television sprite
- Locked portal television sprite
- Rusty headshot
- Mineral sound effect
- Tarot card-back texture

These are not loaded through the generic CSV registry mechanism.

## Entity Counts and Global State

During initialization, several registry loading functions return counts that are passed to `SetEntityTypeCount()`.

Other content counts are assigned directly to global variables, including `WORLD_COUNT` and `ACCESORY_COUNT`.

After content loading, the default player is initialized and assigned to the global player pointers.

## Runtime Data Paths

The loading code currently uses paths relative to the working directory, such as:

```text
data/tables/
data/sprites/
data/audio/
```

Consequently, the game must be launched from a working directory where these relative paths resolve correctly.

# Architecture

## Shared Type Definitions

The `src/defs/` directory contains shared structure and type definitions, organized by domain. These definitions are separated from subsystem behavioral headers so that code throughout the project can reference shared data structures without necessarily including the corresponding subsystem's behavioral interface.

## Registry and Entity Definitions

The registry system provides globally accessible, fixed-capacity arrays of shared entity definitions. These registries are populated from CSV files during initialization.

Examples include:

- `ENEMY_REGISTRY`
- `ITEM_REGISTRY`
- `CHARACTER_REGISTRY`
- `PLANT_REGISTRY`
- `PORTAL_REGISTRY`
- `PROJECTILE_REGISTRY`
- `RECIPE_REGISTRY`

The registry interface provides lookup functions such as `GetName()`, `GetSprite()`, `GetDefaultTraitFlags()`, and `GetEntityWeaponId()`. This allows gameplay and rendering code to retrieve definition data without directly implementing registry-specific lookup logic.

### Definitions and Runtime Instances

The architecture distinguishes shared entity definitions from individual map entities.

A `MapEntity` references an entity definition through its entity type and entity ID. Individual runtime state can be maintained separately through map-owned components.

For example, an enemy's shared definition supplies its species name, sprite, weapon ID, and base statistics. Its current combat state is maintained through a combat component associated with its map entity.

This allows multiple instances to share a definition while maintaining independent runtime state.

The player is currently represented by a global `GLOBAL_PLAYER` instance, with `PLAYER` providing a global pointer to that instance.

## Registry Initialization and Data Loading

`InitRegistries()` initializes shared assets and loads registry data from CSV files under `data/tables/`.

A generic `LoadRegistry()` function reads a CSV file and invokes a supplied parser for each data row. Individual parsers populate the appropriate registry.

Registry initialization also loads shared raylib textures and audio resources.

## Application Lifecycle

`main.c` coordinates the application lifecycle:

1. Initialize the raylib window and audio device.
2. Allocate and initialize `Gamestate`.
3. Initialize registries and shared assets.
4. Enter the main update/draw loop.
5. Shut down game and registry resources.

`Gamestate` is the top-level application state. `UpdateScene()` and `DrawScreen()` dispatch to the appropriate screen-level functionality based on the current `GameScreen`.

`CloseGame()` handles game-state cleanup and frees the allocated `Gamestate`.

*Note: Registry and game-resource shutdown ordering is an area for further review.*

### Entity Definitions and Runtime Instances

Mineral Quest separates shared entity definitions from individual instances placed in the game world.

#### Shared Definitions

Entity definitions are stored in globally accessible registries, such as `ENEMY_REGISTRY`, `ITEM_REGISTRY`, `CHARACTER_REGISTRY`, and `PLANT_REGISTRY`.

These definitions describe shared properties of an entity type, including names, sprites, base statistics, equipment associations, and default traits.

Gameplay and rendering systems access definition data through registry lookup functions such as `GetName()`, `GetSprite()`, and `GetDefaultTraitFlags()`.

#### Map Entities

Individual world entities are represented by `MapEntity`.

A map entity stores:
- Entity type and definition ID.
- Unique runtime instance ID.
- World position and altitude.
- Trait and element flags.
- References to associated runtime components.

The combination of `EntityType` and `entity_id` identifies the shared definition used by that instance. `instance_id` distinguishes individual instances.

#### Runtime Components

Mutable runtime state is stored separately in map-owned component arrays.

Currently defined components include:

- `MovementComponent`: movement behavior, velocity, speed, jumping state, and target position.
- `CombatComponent`: current HP, MP, experience, and combat-related state.

A `MapEntity` references its components using component IDs. Components are allocated from fixed-capacity pools, with active slots tracked using `is_active`. Released slots can be reused.

For example, multiple enemies can reference the same enemy definition while maintaining independent combat components and current HP values.

#### Player Representation

The player is also represented by a `MapEntity`, but is stored separately as `Map.player` rather than in the ordinary map entity collection.

This provides a dedicated, stable location for the player while allowing the same entity representation and component system to be used.

The player receives a special instance ID and has a dedicated movement-component initialization path. The global `GLOBAL_PLAYER` and `PLAYER` variables provide access to the player's broader gameplay data.

#### Map Structure and Entity Collection
The `Map` structure owns the data associated with an individual map, including its tile grid, dimensions, player entity, ordinary entity collection, runtime component pools, building zones, active node IDs, and floating text pool.

Ordinary map entities are stored in a fixed-capacity array, `Map.entities`, with `entity_count` tracking the number of active entities. The player is stored separately in `Map.player`.

`AddEntity()` initializes a new entity in the next available collection slot and assigns it a unique runtime instance ID. `RemoveEntityAt()` releases its associated component slots and uses swap-removal to fill the vacated position with the last active entity.

Movement and combat components are stored in separate fixed-capacity pools owned by the map. Map entities reference their assigned components through component IDs. Released component slots can be reused.

Building zones are maintained separately as a dynamically allocated linked list. The map also maintains fixed-capacity storage for active node IDs and floating text.
#### Spatial Rendering Buckets

`Map` maintains a row-based array of spatial buckets used during rendering.

Each bucket contains a linked list of `MapEntity` pointers. An entity is assigned to a bucket according to its current grid row, derived from its world-space Y position. The `next_in_bucket` field links entities occupying the same row.

The renderer rebuilds these buckets each frame from the active entity collection. The player is inserted separately when player rendering is enabled.

During drawing, the renderer processes visible map rows in order:

1. Terrain tiles and exposed wall faces.
2. Building geometry.
3. Entities assigned to the current row.

Camera bounds restrict rendering to the visible portion of the map. Additional rendering passes handle water effects, player occlusion, and floating text.

The buckets are temporary rendering structures rather than the authoritative entity collection. Entity storage remains in `Map.entities`, with the player stored separately in `Map.player`.

#### Map Loading and Saving

Maps are stored as text-based `.map` files under `data/maps/`.

The file format stores authored map data in distinct sections:

- Metadata: map dimensions and name.
- Grid types: terrain type for each tile.
- Grid heights: height value for each tile.
- Entities: entity type, grid coordinates, and registry definition ID.
- Buildings: building bounds, height range, floor count, and door position.
- Active nodes: IDs of activated map nodes.

`SaveMap()` serializes this authored data to disk. Entity positions are converted from world-space coordinates into grid coordinates when saved.

`LoadMap()` reconstructs the runtime map from the file. It restores tile data, calculates isometric positions, creates map entity instances, retrieves their default traits from the registries, and allocates the runtime components required by each entity type.

Enemy combat components are initialized using the enemy definition's base HP and MP. Characters and enemies receive movement components initialized with default wandering behavior.

Building zones are reconstructed as dynamically allocated linked-list entries. Active node IDs are restored into the map's fixed-capacity active-node array.

The file stores authored world data rather than a complete runtime snapshot. Runtime instance IDs, component state, current enemy HP/MP, and temporary rendering data are not serialized. These are reconstructed or initialized during loading.

The player is not stored in the map file. Gameplay initializes the player separately through `InitMap()`.

#### Editor Map Creation

The map editor supports creating new maps and loading existing maps.

New map creation begins with an `EditorForm`, which collects the map name, width, and height. When the form is confirmed, `ProcessForm()` calls `InitNewMap()` to initialize the map and `InitSelection()` to create the editor's tile-selection buffer.

New maps are initialized without a player. The editor provides tools for modifying terrain, adjusting tile heights, placing entities, and creating building zones.

Existing maps are loaded through `LoadMap()`. After loading, the editor initializes its selection buffer using the loaded map dimensions.

Both workflows operate on the shared `Map` structure. The editor does not maintain a separate map representation or serialization format. Saving delegates to `SaveMap()`.

Editor interaction state, including the active editing tool and tile selection, is maintained separately from persistent map data.

## Gameplay Session Architecture

`Gamestate` is the top-level application state structure. It owns the active `Map`, camera, main menu, gameplay session, and editor session.

The gameplay and editor sessions are maintained as separate embedded structures within `Gamestate`. Both operate on the shared map owned by `Gamestate`.

### PlaySession

`PlaySession` maintains the state and supporting data for an active gameplay session.

Its members include:

- `Player *player`: Pointer to the global player data.
- `ScriptManager manager`: Dialogue and script execution state.
- `PlayState state`: Current gameplay state.
- `DisplayMenu menu_mode`: Currently selected gameplay menu.
- `Menu menu`: Shared menu representation.
- `pendingItemName`: Pending item name storage.
- `WeaponsMenu weapons_menu`: Weapons interface state.
- `EquipMenu equip_menu`: Equipment interface state.
- `NodeMenu node_menu`: Node interaction interface state.

The map and camera are not owned by `PlaySession`; they remain part of `Gamestate`.

### Gameplay State Types

Gameplay uses three related enums to organize its interface and execution flow:

- `GameScreen` selects the application-level screen.
- `PlayState` selects the current gameplay mode.
- `DisplayMenu` selects the active gameplay menu interface.

This separates application navigation, gameplay state transitions, and menu selection.

### Session Initialization

`InitPlaySession()` initializes the gameplay session, selects the starting map, initializes the map's player representation, and positions the player at the starting destination.

It also initializes the dialogue script manager, camera position, equipment menu state, and player combat animation state.

### Gameplay State Machine

`UpdatePlaySession()` captures input once per frame, obtains the frame delta, and dispatches updates according to the current `PlayState`.

Gameplay states include:

- `ADVENTURE_STATE`: Main gameplay loop.
- `MENU_SELECT`: Menu selection.
- `DISPLAY_MENU`: Active inventory or interface menu.
- `DIALOG_PROMPT`: Script-driven dialogue.
- `GATHER_PROMPT`: Item collection popup.
- `NODE_MENU`: Node interaction interface.
- `GAME_OVER`: Game-over state.

The frame delta is capped before being passed to gameplay updates.

### Menu Architecture

Mineral Quest uses three menu patterns, depending on the purpose and interaction requirements of each interface.

#### System Menus

`SystemMenu` provides command-oriented navigation. It stores command IDs, a selection index, and a menu title.

`DrawSystemMenu()` resolves command IDs through the command registry to display their labels and descriptions. `UpdateSystemMenu()` handles navigation and returns the selected command ID when the player confirms a selection.

The selected command is then dispatched through the command interface, which invokes its callback with a context pointer. This allows commands to operate on the relevant application or session state.

This pattern is used for application-level navigation and editor commands.

#### Command Dispatch

Commands are defined through the command registry and associated with callback functions through a separate callback table.

The command interface provides functions for retrieving command labels and descriptions, as well as executing a command by ID.

`ExecuteCommand()` invokes the callback associated with the selected command and passes along a generic context pointer. The callback interprets this pointer according to its own requirements.

This allows commands to operate at different levels of the application. Main-menu commands receive the `Gamestate` pointer to initialize or transition between major application modes, while editor commands can receive the `EditSession` pointer to change editor-specific state.

The system menu is therefore responsible for command selection, while the command interface and callbacks handle execution.

#### Entity Menus

`Menu` provides a reusable structure for browsing collections of entities associated with a particular `EntityType`.

Menu contents are populated from player inventory data through rebinding functions such as `RebindItemMenu()` and `RebindPlantMenu()`. These functions collect the IDs of owned entities and pass them to `FillMenu()`.

The menu stores these IDs and the associated browsing and interaction state. The underlying inventory remains the source of truth; the menu provides a navigable view of its contents.

`MenuRenderData` separates presentation from menu state. Individual interfaces prepare labels, descriptions, context tags, and effect information, then pass that data to the shared `DrawMenu()` renderer.

Individual entity menus retain their own content preparation and interaction logic. For example, the item inventory handles consumable use and equipment assignment, including prompts for selecting replacement slots. The plant inventory uses the same browsing and rendering foundation with plant-specific information.

#### Custom Menus

Some interfaces have specialized interaction requirements and maintain dedicated state structures with their own update and rendering logic.

Examples include:

- `WeaponsMenu`: Weapon grid navigation, weapon inspection, and material application.
- `EquipMenu`: Equipment selection and assignment.
- `NodeMenu`: Node selection and confirmation.
- Mineral inventory: Displays mineral definitions and player inventory counts through a dedicated interface.

These interfaces are not required to use the generic entity menu structure.
### Adventure Updates

`UpdateAdventure()` coordinates the major gameplay systems, including targeting, combat, player movement, physics, hazards, buffs, collectibles, interaction, camera adjustment, and portal detection.

Gameplay systems are invoked through their respective subsystem interfaces rather than being implemented entirely within the session controller.

Hitstop temporarily suspends several gameplay updates, including physics, combat, movement, and collectible checks.

### Map Transitions

`ChangeMap()` loads a new map into the existing `Gamestate.map`, initializes its player representation, and positions the player at the supplied destination.

The global player data remains separate from the map representation, allowing player progression to persist across map transitions.

### Dialogue and Menus

Dialogue updates are delegated to the script manager. The gameplay session switches between dialogue and adventure states according to whether the script manager has an active interaction.

Menu selection and display are managed through `PlaySession.menu_mode`. Individual menu interfaces receive input through their respective update functions.
