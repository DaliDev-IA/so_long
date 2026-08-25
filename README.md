# So Long — 2D Game and Graphics Programming in C

A **42 School** graphics project built in C with MiniLibX. The objective is to load and validate a map, render a small 2D world, manage player movement and game state, and provide a complete playable loop.

## What this project demonstrates

- Event-driven programming in C
- Basic 2D graphics and texture rendering
- Window creation and input handling with MiniLibX
- Map parsing and structural validation
- Game-state management
- Collision and movement logic
- Resource initialization and cleanup
- Working with external libraries and X11 dependencies

## Game principles

The game loads a `.ber` map containing the world layout. A valid map must define the player, collectibles, an exit and the surrounding walls correctly.

The player moves through the map, collects all required items and reaches the exit while the program tracks movement and updates the rendered scene.

## Project structure

The repository is organized around several responsibilities:

- `init_map/` — map and image initialization
- `parssing/` — map validation and parsing
- `fonctions_utils/` — utility functions and gameplay helpers
- `maps/` — sample map files
- `textures/` — graphical assets
- `external/` — MiniLibX and reusable support libraries

The project also integrates `get_next_line`, `libft` and `ft_printf` utilities.

## Build

The project Makefile is located in `srcs/`:

```bash
cd srcs
make
```

This builds the `so_long` executable together with its required libraries.

## Usage

```bash
./so_long maps/example.ber
```

The program checks the map before launching the graphical window.

## Technical focus

A large part of the project is not the rendering itself, but validating that the map is coherent before the game starts. The implementation must reject malformed maps, initialize graphical resources safely, keep track of the player's position and collectibles, and release resources correctly when the game ends.

## Why it matters

So Long was my first project where low-level C code became an interactive application. It connected parsing, memory management and program architecture with visual feedback and user input.

## Project context

This repository is part of my **42 School software-engineering journey**. The source code is intentionally public as a record of my learning progression and technical work.

---

**Mohamed Ali Chamsa**  
Software & AI Builder · Entrepreneur · 42 School