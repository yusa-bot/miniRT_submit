*This project has been created as part of the 42 curriculum by ayusa, fnakamur*

# Description

**miniRT** is a first ray tracer built in C with [MiniLibX](https://github.com/42Paris/minilibx-linux).

The program reads a scene description file (`.rt`), shoots a ray from the camera through every pixel, finds the closest intersection with the objects in the scene, and paints the result into a MiniLibX window.

```
camera --ray--> object --shadow ray--> light
   ^                                     |
   +------- we walk this path backward --+
```

**Supported primitives**
- Plane (`pl`)
- Sphere (`sp`)
- Cylinder (`cy`) — side + two flat caps

**Window behavior**
- `ESC` closes the window
- Clicking the red cross on the window frame closes the window

# Instructions

**Requirements**
- `cc` / `clang`
- `make`
- MiniLibX (OpenGL version on macOS, X11 version on Linux — both are vendored in this repo)
- On Linux: `libX11`, `libXext`, `libm`
- On macOS: `OpenGL.framework`, `AppKit.framework`

**Compilation**
```
make
```
The Makefile auto-detects the OS and picks the correct MiniLibX build and link flags.

**Execution**
```
./miniRT scenes/<*.rt>
```

**Cleanup**
```
make clean    # remove object files
make fclean   # also remove the binary and library archives
make re       # fclean + all
```

# .rt scene file format

A scene file is a plain text file. Each non-empty line describes one element. Fields are separated by whitespace; vector and color components are separated by commas.

| Id | Element | Syntax |
|----|---------|--------|
| `A` | Ambient | `A <ratio[0..1]> <R,G,B>` |
| `C` | Camera | `C <x,y,z> <nx,ny,nz> <fov[0..180]>` |
| `L` | Light | `L <x,y,z> <ratio[0..1]> <R,G,B>` |
| `sp` | Sphere | `sp <x,y,z> <diameter> <R,G,B>` |
| `pl` | Plane | `pl <x,y,z> <nx,ny,nz> <R,G,B>` |
| `cy` | Cylinder | `cy <x,y,z> <nx,ny,nz> <diameter> <height> <R,G,B>` |

- `A`, `C`, `L` must appear exactly once.
- Orientation vectors are 3D normalized vectors in `[-1, 1]`.
- Colors are `R,G,B` in `[0, 255]`.
- On any malformed input, the program prints `Error\n` followed by a message, then exits.

**Example scene** (`scenes/minimalist.rt`)
```
A  0.2              255,255,255
C  -50,0,20 1,0,0   70
L  -40,0,30 0.7     255,255,255
pl 0,0,0   0,1.0,0  255,0,225
sp 0,0,20  20       255,0,0
cy 50.0,0.0,20.6 0,0,1.0 14.2 21.42 10,0,255
```

Other ready-to-use scenes live in [scenes/](scenes/) (ambient test, shadow test, FOV sweeps, etc.).

# Resources
- [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html)

## AI Usage

- Pre-review using AI agent (gemini cli)
- Identifying areas for computational load reduction
- Creating test scene files
- Use Notebook LM to create slides and deepen your understanding of cross-point algorithms.
- Diagramming algorithms for code generation and understanding assistance using Claude Code