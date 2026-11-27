*This project has been created as part of the 42 curriculum by sdadak, bkara.*

# CUB3D

## Description
**cub3D** is a graphics project inspired by the iconic 1992 game *Wolfenstein 3D*. The primary goal of this project is to explore ray-casting principles and implement a dynamic, real-time 3D visual perspective inside a 2D labyrinth using the C language and the **miniLibX** graphical library.

The program reads and parses a map configuration file (`.cub`), validates the scene format, and renders walls with directional textures (North, South, East, West) and solid floor and ceiling colors. Players can navigate smoothly inside the maze using the keyboard.

## Features
- **Raycasting Engine:** Uses the Digital Differential Analysis (DDA) algorithm for fast and accurate grid-based raycasting.
- **Perspective Correction:** Corrects the fisheye distortion by calculating perpendicular wall distances.
- **Texture Mapping:** Accurate horizontal and vertical alignment of directional textures onto walls.
- **Map Parsing & Validation:** Strict validation of map boundaries, closed walls (`'1'`), valid characters (`0`, `1`, `N`, `S`, `E`, `W`, spaces), valid RGB color formatting, and single player start location.
- **Player Movement & Controls:** WASD movement keys, left/right arrow rotation keys, and window closure handling (ESC key or clicking the window close button).

## Instructions

### Prerequisites
Make sure the required X11 and OpenGL development libraries are installed on your Linux system:
```bash
sudo apt-get update
sudo apt-get install libxext-dev libx11-dev libbsd-dev
```

### Compilation
Clone the repository and run `make` at the root of the project:
```bash
git clone <repository_url> cub3d
cd cub3d
make
```
This will compile the `libft`, `mlx`, and project source files, generating the executable `./cub3D`.

Other standard Makefile rules:
- `make clean`: Removes intermediate object files (`.o`).
- `make fclean`: Removes object files and the `./cub3D` executable.
- `make re`: Recompiles the entire project from scratch.

### Execution
Run the program by providing a valid `.cub` scene description file as the sole argument:
```bash
./cub3D </path/to/the/map/file.cub>
```

### Controls
| Key | Action |
| :--- | :--- |
| `W` | Move forward |
| `S` | Move backward |
| `A` | Move left |
| `D` | Move right |
| `Left Arrow` | Rotate camera view to the left |
| `Right Arrow` | Rotate camera view to the right |
| `ESC` / Window `X` | Safely close the game and free all allocated memory |

## Resources
- [Lode's Computer Graphics Tutorial - Raycasting](https://lodev.org/cgtutor/raycasting.html): Theoretical basis and mathematical reference for the DDA raycasting algorithm.
- [miniLibX Documentation](https://harm-smits.github.io/42docs/libs/minilibx): Reference for window management, image buffer manipulation, and X11 event hooks.
- [3D Game Programming for Teens (Wolfenstein 3D Style)](https://dev.to/adrien/raycasting-in-c-a-wolfenstein-3d-style-engine-1-4h18): Practical implementation details of early 90s FPS rendering techniques in C.
- 42 School subject guidelines and Norminette standards.

### Use of AI
In accordance with 42 AI guidelines, generative AI tools were used during the project for:
- Understanding and visualizing mathematical concepts behind raycasting, camera plane vectors, and DDA edge stepping.
- Debugging edge cases related to near-wall clipping and integer overflow during extreme distance calculations.
No generative AI has been used to generate ANY part of the codebase. All codes are handwritten by us.