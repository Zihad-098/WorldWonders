# World Wonders – C++ OpenGLUT Project

An interactive 2D OpenGL/GLUT travel app. Start at an **airport**, pick one of five destinations
(**China – Great Wall, India – Taj Mahal, Jordan – Petra, Italy – Colosseum, Peru – Machu Picchu**),
explore an animated scene, and return to the airport.

## 1. Build and run (Visual Studio 2022, Windows)

### Option A – vcpkg (easiest)
1. Install vcpkg, then in a terminal: `vcpkg install freeglut:x64-windows` and `vcpkg integrate install`.
2. Open `WorldWonders.sln`, choose **Debug | x64**, press **Ctrl+F5**.
   (Leave `GlutConfig.props` alone – vcpkg supplies headers, libs and the DLL.)

### Option B – prebuilt freeglut / OpenGLUT folder (lab computers)
1. Unzip the library, e.g. to `C:\freeglut` so that `C:\freeglut\include\GL\*.h` and
   `C:\freeglut\lib\x64\freeglut.lib` exist (32-bit: `C:\freeglut\lib\freeglut.lib`).
2. Open `GlutConfig.props` and edit the two `EDIT ME` lines:
   * `GlutDir`     → your library folder
   * `GlutLibName` → `freeglut.lib` or `openglut.lib`
3. Build and run. The post-build step copies `freeglut.dll` / `openglut.dll` next to the .exe if found
   in `<GlutDir>\bin\x64` (or `<GlutDir>\bin` for Win32). Otherwise copy the DLL there yourself.

`Common.h` automatically includes `<GL/openglut.h>`, `<GL/freeglut.h>` or `<GL/glut.h>`, whichever exists.

### Option C – CMake
`File > Open > Folder…` on this directory (uses `CMakeLists.txt`, `find_package(GLUT)`), or
`cmake -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake && cmake --build build`.

If Visual Studio offers to *retarget* the solution (older/newer toolset than v143), accept.

## 2. Controls (same in every scene)
| Input | Action |
|---|---|
| Click a destination button | Open that country (airport) |
| Click **Back to Airport** | Return to the airport |
| 1 – 5 | China, India, Jordan, Italy, Peru |
| A / a | Back to airport |
| Space | Pause / resume animation |
| + / – | Zoom in / out (destination scenes) |
| Arrow keys | Pan the view (only has an effect when zoomed in) |
| Esc | Exit |

## 3. Scenes and animations
| Scene | Landmark | Animation |
|---|---|---|
| Airport | Terminal, tower, runway, planes, departure board, globe, 5 buttons | Taxiing plane, sky plane, clouds, rotating globe, "BOARDING" flips on the board |
| China | Stepped wall over hills, towers, crenellations | Drifting clouds, waving flags |
| India | Dome, 4 minarets, iwan, chhatris, platform | Pool ripples, sparkles, fountain jets, reflection wobble |
| Jordan | Treasury façade in red canyon | Shifting sunlight tint and cliff shadow, camel + rider walking |
| Italy | Colosseum (3 arch tiers, collapsed left side) | Sun crossing sky, clouds, waving flag |
| Peru | Terraces, houses, temple, Huayna Picchu | Drifting clouds and mist, llama walking |

## 4. Code structure
```
main.cpp          GLUT setup, callbacks, shared 16 ms timer (measures elapsed ms)
SceneManager.*    currentScene, animationPaused, setScene(), zoom/pan, overlay, fade-in
Input.*           mouse (window -> 800x600 conversion), keyboard, special keys
Common.*          drawing helpers (shapes, arches, hills, clouds, flags, text, buttons)
Airport.*         airport screen + airportButtonAt() hit-testing
China/India/Jordan/Italy/Peru .h/.cpp   drawX() and updateX(int ms)
```
* Drawing coordinates are **800 × 600**, origin bottom-left; mouse y is flipped and scaled before hit-testing,
  so buttons stay clickable when the window is resized.
* `display()` clears, calls `drawCurrentScene()`, swaps buffers. The timer calls `updateCurrentScene(dt)` and redraws.
  `dt` is in milliseconds, so animation speed is frame-rate independent.
* Each scene keeps its own animation variables in an anonymous namespace; shared globals are defined once in `SceneManager.cpp`.

## 5. Team responsibilities
| Member | Files |
|---|---|
| 1 – Integration | `main.cpp`, `SceneManager.*`, `Input.*`, project files, final build |
| 2 – Airport | `Airport.*` |
| 3 – China + India | `China.*`, `India.*` |
| 4 – Jordan + Italy | `Jordan.*`, `Italy.*` |
| 5 – Peru + QA | `Peru.*`, `Common.*` consistency, test checklist, README |

(Fill in each member's name and unfinished items here before submission.)

## 6. Regression test checklist
- [ ] Airport shows 5 labelled buttons; hover highlights them; each opens the matching scene
- [ ] Back to Airport works in all 5 scenes
- [ ] Keys 1–5 open the right scene from any scene; A returns to the airport
- [ ] Each scene animates; Space pauses and resumes (PAUSED badge appears)
- [ ] +/– zoom and arrow panning work and never show empty edges
- [ ] Resize the window; buttons still respond correctly
- [ ] Esc exits cleanly; Debug and Release both build from clean

## 7. Troubleshooting
* **Cannot open include file `GL/freeglut.h`** → `GlutDir` is wrong in `GlutConfig.props`.
* **LNK1104 cannot open `freeglut.lib`** → wrong `GlutLibName`, or 32/64-bit mismatch (match the platform dropdown to the library folder).
* **Program starts then "freeglut.dll was not found"** → copy the DLL beside the .exe or add its folder to PATH.
* **Black window, nothing moves** → make sure you are running the project that was just built (Debug|x64 vs Win32).
