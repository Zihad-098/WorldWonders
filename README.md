# 🌍 World Wonders – Interactive 2D Travel Application

An interactive **2D travel exploration application** developed using **C++, OpenGL, and GLUT**. The application takes users on a virtual journey from an airport to five iconic destinations around the world, featuring animated landmarks, interactive navigation, and scenic environments.

Explore historical wonders, experience animated environments, and travel between destinations through a simple and interactive interface.

## ✨ Project Overview

**World Wonders** is a standalone desktop application that simulates a virtual travel experience. Users begin their journey at an airport, select one of five international destinations, explore its famous landmark through an animated 2D environment, and return to the airport whenever they want.

This is an **individual software development project**, designed and developed independently.

## 🏛️ Featured Destinations

| Country | Landmark | Interactive Scene |
|---|---|---|
| 🇨🇳 China | Great Wall of China | Stepped walls, towers, hills, and waving flags |
| 🇮🇳 India | Taj Mahal | Domes, minarets, fountains, pool ripples, and reflections |
| 🇯🇴 Jordan | Petra Treasury | Red canyon, shifting sunlight, and animated camel |
| 🇮🇹 Italy | Colosseum | Three-tier architecture, moving sun, and waving flag |
| 🇵🇪 Peru | Machu Picchu | Mountain terraces, temples, houses, and walking llama |

## ✈️ Airport Environment

The airport acts as the application's main navigation hub.

Features include:
- Airport terminal and control tower.
- Runway and animated aircraft.
- Departure board with animated boarding status.
- Rotating globe.
- Moving clouds and airplanes.
- Five interactive destination buttons.
- Hover-based button highlighting.

## 🎬 Animation Features

Each destination has its own animation system.

- **Airport:** Taxiing aircraft, flying planes, drifting clouds, rotating globe, and animated departure board.
- **China:** Drifting clouds and waving flags.
- **India:** Pool ripples, sparkles, fountain jets, and reflection effects.
- **Jordan:** Dynamic sunlight, cliff shadows, and walking camel with rider.
- **Italy:** Moving sun, drifting clouds, and waving flag.
- **Peru:** Moving clouds, atmospheric mist, and walking llama.

## 🎮 Controls

| Input | Action |
|---|---|
| Mouse Click | Select a destination |
| 1 | Travel to China |
| 2 | Travel to India |
| 3 | Travel to Jordan |
| 4 | Travel to Italy |
| 5 | Travel to Peru |
| A / a | Return to Airport |
| Space | Pause / Resume animation |
| + / - | Zoom In / Zoom Out |
| Arrow Keys | Pan the destination view |
| Esc | Exit application |

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Graphics Library:** OpenGL
- **Windowing and Input:** GLUT / FreeGLUT / OpenGLUT
- **IDE:** Microsoft Visual Studio 2022
- **Build System:** Visual Studio / CMake
- **Package Manager:** vcpkg (optional)

## 📂 Project Structure

```text
WorldWonders/
│
├── main.cpp
├── Common.h
├── Common.cpp
│
├── SceneManager.h
├── SceneManager.cpp
│
├── Input.h
├── Input.cpp
│
├── Airport.h
├── Airport.cpp
│
├── China.h
├── China.cpp
│
├── India.h
├── India.cpp
│
├── Jordan.h
├── Jordan.cpp
│
├── Italy.h
├── Italy.cpp
│
├── Peru.h
├── Peru.cpp
│
├── WorldWonders.sln
├── CMakeLists.txt
├── GlutConfig.props
│
└── README.md
```

## ⚙️ Installation and Setup

### Requirements

- Windows 10/11
- Visual Studio 2022
- C++ development workload
- OpenGL-compatible graphics environment
- FreeGLUT or OpenGLUT

### Option 1: Using vcpkg

1. Install [vcpkg](https://github.com/microsoft/vcpkg).
2. Open the terminal and execute:

```bash
vcpkg install freeglut:x64-windows
vcpkg integrate install
```

3. Clone the repository:

```bash
git clone https://github.com/Zihad-098/WorldWonders.git
```

4. Open `WorldWonders.sln` in Visual Studio 2022.
5. Select **Debug | x64**.
6. Build and run using `Ctrl + F5`.

### Option 2: Using Prebuilt FreeGLUT

1. Download and extract FreeGLUT.
2. Configure `GlutConfig.props` with the correct library directory.
3. Set the appropriate library name.
4. Ensure the required DLL is available beside the executable.
5. Build and run the project.

### Option 3: Using CMake

```bash
cmake -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg-path>/scripts/buildsystems/vcpkg.cmake

cmake --build build --config Release
```

## 🧠 Technical Highlights

This project incorporates several graphics programming concepts:

- 2D geometric modelling and object composition.
- Scene management and modular programming.
- Keyboard and mouse event handling.
- Interactive navigation and hit detection.
- Animation using time-based updates.
- Zooming and panning transformations.
- Dynamic environmental effects.
- Reusable drawing utilities.
- Window resizing and coordinate conversion.

### Animation Architecture

The application uses a shared timer callback with a 16 ms update interval. Animation updates use elapsed time in milliseconds to maintain consistent movement independently of frame rate.

### Scene Management

A centralized scene manager controls:
- Current destination.
- Scene transitions.
- Animation pause and resume.
- Zoom and pan.
- Scene overlays and fade-in effects.

## 👨‍💻 Developer

**Zihad Hossen**

- GitHub: [@Zihad-098](https://github.com/Zihad-098)
- LinkedIn: [Zihad Hossen](https://www.linkedin.com/in/zihad-hossen-ai/)

**Project Type:** Individual Project  
**Domain:** Computer Graphics | Software Development  
**Language:** C++

## 🚀 Future Improvements

- Add more international landmarks.
- Introduce richer environmental animations.
- Improve visual effects and scene transitions.
- Add interactive information panels for historical landmarks.
- Enhance the airport experience with additional travel interactions.

## 📜 License

This project is developed for educational and portfolio purposes. All rights and usage permissions should be determined by the repository owner.

---

⭐ If you find this project interesting, consider giving the repository a star!
