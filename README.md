## Scientools — C++20 Numerical & ODE Simulation Engine

[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://en.cppreference.com/w/cpp/20)
[![CMake](https://img.shields.io/badge/CMake-3.20%2B-green.svg)](https://cmake.org/)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

A lightweight, Scilab-inspired numerical computation and dynamical-systems environment built from first principles in **C++20**. It combines a pure C++ math and ODE integration core with **Lua** (`sol2`) scripting, multithreaded parameter sweeps, and a **Qt/QML** interface with planned 2D mechanical simulation and plotting.

---

## Architecture Overview
The project separates the simulation engine from scripting and UI layers so core math and numerical routines can be tested and run independently:
```text
+-------------------------------------------------------+
|                   Qt / QML Frontend                   |
|   Controls, parameters, plots & planned 2D views      |
+---------------------------+---------------------------+
                            |  Q_PROPERTY / signals / buffers
                            v
+-------------------------------------------------------+
|              Lua Scripting Layer (sol2)               |
|   Rapid model/RHS prototyping, parameters & sweeps    |
+---------------------------+---------------------------+
                            |  C++20 bindings / std::span
                            v
+-------------------------------------------------------+
|          Pure C++20 Math & ODE Solver Core            |
|  Column-major Matrix + OpenBLAS/LAPACKE + RK4 solver  |
+---------------------------+---------------------------+
                            |  std::jthread + atomic index
                            v
+-------------------------------------------------------+
|             Parallel Parameter Sweep Engine           |
|   Worker threads + openblas_set_num_threads(1)        |
+-------------------------------------------------------+

```
---

## ✨ Key Components
- **Math & Linear Algebra Core** (`Matrix` + **OpenBLAS / LAPACKE**): Uses column-major memory layout compatible with **Fortran/BLAS/LAPACK** conventions for matrix operations and linear solvers, keeping the numerical core free of UI dependencies.
- **ODE Solver** (**Fixed & Adaptive RK4**): Integrates first-order systems $\frac{d\mathbf{y}}{dt} = \mathbf{f}(t, \mathbf{y})$ using `std::span` and reusable buffers to avoid unnecessary allocations and copies during stepping.
- **Lua Scripting Biridge** (`sol2`): Exposes matrix and solver routines to Lua scripts for fast equation prototyping, parameter adjustments, and experiment orchestration without recompilation.
- **Multithreaded Parameter Sweeps** `(std::jthread)`: Runs independent parameter points across worker threads using atomic work indices and per-slot result writes, paired with `openblas_set_num_threads(1)` to avoid thread oversubscription.
- **Qt / QML UI & Planned Features**: Provides interactive controls, state bindings, plotting (such as Qt Graphs or custom items), and a planned path toward 2D mechanical systems (pendulums, mass-spring systems, planar kinematics) and 2D visualization.

---

## Project Structure

```text
scientools
├── CMakeLists.txt              # Build configuration and dependencies
├── README.md
├── LICENSE
├── include/                    # Public headers 
├── src/                        # implementation files
│   ├── main.cpp 
├── qml/                        # UI .qml files
├── docs                        # Notes and diagrams 
├── scripts/                    # script files
│   └── example_sim.lua
└── tests/                      # unit tests
```
---

## 🛠️ Dependencies

* **Compiler:** C++20-capable compiler (e.g., GCC 14 / Clang)
* **Build System:** CMake + Ninja (or Make)
* **Graphics & UI:** `OpenBlas, LAPACKE, lua, sol2, Qt/QML`

---

## 🚀 Building & Running

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```
---

## 🗺️ Roadmap
* [ ] **Core V1 Engine**: Column-major Matrix with OpenBLAS/LAPACKE, fixed- and adaptive-step RK4 solver using `std::span`, and `sol2` Lua bindings.
* [ ] **Parallel Sweeps**: Thread-safe parameter sweeps with `std::jthread` and isolated per-thread Lua states when scripts execute concurrently.
* [ ] **Qt / QML Integration**: Property bindings, interactive parameter controls, and trajectory/phase plotting.
* [ ] **2D Mechanical Simulation**: Planar equations of motion (pendulums, mass-spring systems, rigid/point 2D state) and 2D visualization.

---

### 📜 License

Distributed under the GNU General Public License v3.0. See LICENSE for more information

---
### 🤝 Contributing

Contributions, bug reports, and feature requests are welcome! Feel free to check the Issues page.
