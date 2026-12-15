# Mineral Quest

Mineral Quest is a long-term game and engine development project: a 2D isometric action JRPG built around exploration, platforming, collecting, resource management, and crafting.

The project includes both the game itself and the custom engine and supporting systems being developed to power it.

## Technology

- **Language:** C (C99)
- **Graphics and game framework:** [raylib](https://www.raylib.com/)
- **Compiler:** GCC
- **Build system:** GNU Make
- **Editor:** Zed
- **Version control:** Git and GitHub

## Project Structure

### Source code

The `src/` directory contains the game's source code, organized by responsibility.

| Directory | Responsibility |
|---|---|
| `core/` | Core utilities, camera tools, and selection buffers |
| `defs/` | Shared type definitions and constants |
| `editor/` | In-game editing tools |
| `engine/` | Game entry point and game-state management |
| `environment/` | Map representation and loading |
| `play/` | Gameplay sessions, combat, interaction, and inventory |
| `registry/` | Data registries, loading, and command registration |
| `rendering/` | Map, mineral, tarot, and visual-effect rendering |
| `systems/` | Gameplay systems such as player, physics, input, behavior, and scripting |
| `ui/` | Menus, dialogue, inventories, and interface components |

### Game data

The `data/` directory contains game content and data files.

| Directory | Contents |
|---|---|
| `audio/` | Audio assets |
| `maps/` | Isometric map files |
| `sprites/` | Sprite and image assets |
| `tables/` | CSV data tables used by game systems and registries |

The tables currently include data for characters, enemies, items, minerals, plants, recipes, weapons-related content, tarot, dialogue, projectiles, worlds, and other game systems.

## Building and Running

The project uses a Makefile to compile the C source files and link the game with raylib.

Build the game:

```bash
make
```

Run the game:

```bash
make run
```

Clean generated build files:

```bash
make clean
```

The compiled executable is placed at:

```text
bin/game
```

### Compilation Database

The project uses [Bear](https://github.com/rizsotto/Bear) to generate `compile_commands.json` for editor and language-server tooling.

```bash
make bear
```

## Development

Mineral Quest is under active development. Its architecture, engine systems, gameplay features, and content formats will evolve as the project grows.

See `DEVELOPMENT.md` for build details and development conventions, and `ARCHITECTURE.md` for an overview of the engine and game systems.

## Project Status

This is an ongoing development project. Features, systems, and content are subject to change.
