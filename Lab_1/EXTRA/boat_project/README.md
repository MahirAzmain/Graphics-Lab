# Interactive 2D Boat - Computer Graphics Project

This project demonstrates interactive dynamic 2D objects using computer graphics techniques with hierarchical transformations.

## Features

- **Interactive Boat Design**: A motor yacht with multiple parts including:
  - Hull (pale lavender)
  - Waterline (dark blue stripe)
  - Main deck cabin (peach/salmon colored)
  - Windows (dark blue/black)
  - Flybridge (upper deck, white)
  - Railings
  - Propellers
  - Door
  - Antenna/Mast

- **Hierarchical Transformations**:
  - **Whole Boat Transformations**: Move, rotate, and scale the entire boat
  - **Individual Part Transformations**: Transform specific parts independently
    - Propellers can rotate
    - Door can translate (open/close)
    - Windows can scale

## Controls

### Whole Boat Transformations:
- **R/T**: Rotate boat clockwise/counterclockwise
- **W/S**: Move boat up/down
- **A/D**: Move boat left/right
- **X/C**: Scale boat horizontally (wider/narrower)
- **Y/U**: Scale boat vertically (taller/shorter)

### Individual Part Transformations:
- **Q/E**: Rotate propellers clockwise/counterclockwise
- **F/G**: Translate door (open/close)
- **Z/V**: Scale windows (larger/smaller)

### General:
- **ESC**: Exit application

## Project Structure

```
boat_project/
├── main.cpp                    # Main application code
├── shaders/
│   ├── vertex_shader.glsl      # Vertex shader
│   └── fragment_shader.glsl    # Fragment shader
└── README.md                   # This file
```

## Building

Make sure you have:
- OpenGL 3.3+
- GLFW
- GLAD
- GLM

Compile with:
```bash
g++ -std=c++11 main.cpp -o boat -lglfw -lGL -ldl -I/path/to/glad/include -I/path/to/glm
```

Or use the provided Makefile (if available).

## Technical Details

- Uses OpenGL 3.3 Core Profile
- Shaders are loaded from separate files
- Hierarchical transformation matrices for whole boat and individual parts
- Each part maintains its position relative to the boat while allowing independent transformations

