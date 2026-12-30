# Physics Monorepo
A physics repository that will host a variety of real-time physics simulations that each act and are developed as independent projects. Programmed in C++ for performance and efficiency

## Overview
I started this project as a result of getting really interested in HPC (High-Performance Computing) from my previous [space-sim](https://github.com/Coverst-ux/space-sim) project. And I thought what better way to continue on the path of HPC and simulations than go from the ground up due to me previously starting at an awkward complex stage. Since space-sim introduced some CS topics I hadn't learnt yet or covered in my self-study and didn't know how to replicate per se. Specifically the Barnes-Hut octree.

What I'll be simulating:
- Bouncing Ball Simulation
- Two-Body Collision Simulation with manual memory management
- Magnetic Pendulum fractal using RK4 Integration
- Stellar Wind 
- Galaxy mergers using FMM (Fast Multipole Method)

FMM (Fast Multipole Method) is a numerical algorithm used to calculate gravitational forces in large-scale N-body simulations. 

## Tech Stack
- C++
- Raylib
- Dear ImGui (Simulation interface/selector, therefore will be introduced later)
- CMake (planned)

## Project Structure

```text
Physics Monorepo/
├── simulations/
│   └── bouncing-ball/
│       ├── src/
│       │   ├── ball/
│       │   ├── physics/
│       │   ├── particles/
│       │   └── trail/
│       └── ...
├── README.md
└── LICENSE
```
## Building and Running

### Requirements
- Windows
- C++20-compatible compiler (GCC recommended)
- MSYS2 UCRT64 toolchain
- [Raylib](https://www.raylib.com/) 

### Build
Compile the simulation using the following command from the project root in **PowerShell**:

```powershell
g++ -std=c++20 -Wall -Wextra simulations/bouncing-ball/src/main.cpp simulations/bouncing-ball/src/ball/ball.cpp simulations/bouncing-ball/src/physics/collisions.cpp simulations/bouncing-ball/src/particles/particles.cpp simulations/bouncing-ball/src/trail/trail.cpp -o simulations/bouncing-ball/src/main.exe -Isimulations/bouncing-ball/src -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lraylib -lopengl32 -lgdi32 -lwinmm
```

### Run

```powershell
.\simulations\bouncing-ball\src\main.exe
```




