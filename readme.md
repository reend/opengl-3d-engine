# Knife Engine

Knife is a lightweight 3D game engine demo written in modern C++20 and built on OpenGL 3.3 Core. The project focuses on real-time rendering, skeletal animation, and third-person character control.

The engine is designed around simplicity, explicit resource management, and a modular architecture, avoiding unnecessary abstractions and external game engine frameworks.

## Model
- https://www.fab.com/listings/8a1e8abf-c1b0-4554-8b1c-6ffb6244c75c

## Features

- OpenGL 3.3 Core rendering pipeline
- FBX model and animation loading
- GPU-based skeletal animation
- Linear Blend Skinning
- Keyframe interpolation using LERP and SLERP
- Smooth animation blending between Idle and Walk
- Third-person orbital camera
- Camera-relative character movement
- Texture loading and mipmapping
- Frame-rate-independent movement and animation
- RAII-based resource management

## Architecture

Knife separates engine functionality from the game entry point. The engine is built as a static library and organized into three main modules.

### Core

Responsible for the application lifecycle, main loop, frame timing, file operations, and coordination between engine subsystems.

### Platform

Provides window management, OpenGL context initialization, keyboard and mouse input, and event handling through GLFW.

### Renderer

Responsible for graphics resources, rendering, model loading, camera transformations, and skeletal animation.

Skeletal transformations are calculated on the CPU, while vertex deformation is performed on the GPU using vertex shaders. Animation blending operates on local bone transformations using linear and spherical interpolation.

## Project Structure

```
Knife/
├── assets/
│   ├── models/
│   ├── shaders/
│   └── textures/
├── engine/
│   ├── include/Engine/
│   │   ├── Core/
│   │   ├── Platform/
│   │   └── Renderer/
│   ├── src/
│   │   ├── Core/
│   │   ├── Platform/
│   │   └── Renderer/
│   └── CMakeLists.txt
├── external/
├── game/
│   ├── src/
│   └── CMakeLists.txt
└── CMakeLists.txt
```

## Technology Stack

| Technology | Purpose |
|---|---|
| C++20 | Core programming language |
| OpenGL 3.3 Core | Real-time rendering |
| GLSL 330 | Shader programming |
| GLFW | Window management and input |
| GLAD 2 | OpenGL function loading |
| GLM | Vector, matrix, and quaternion mathematics |
| Assimp | 3D model and animation importing |
| stb_image | Texture loading |
| CMake | Build configuration |
| Ninja | Build system |

## Controls

| Input | Action |
|---|---|
| W / A / S / D | Character movement |
| Mouse | Camera rotation |
| Escape | Exit application |

## Design Principles

- Modern C++ and RAII
- Modular engine architecture
- Explicit ownership and resource lifetime
- Separation of platform and rendering functionality
- Minimal dependencies
- GPU-accelerated rendering and animation

## Project Status

Knife v0.1 is a minimal 3D engine demo showcasing a custom rendering pipeline, animated 3D characters, and interactive third-person gameplay on Linux.