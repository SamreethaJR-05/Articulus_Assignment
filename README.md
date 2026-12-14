# Articulus C++ Assignment

This project contains two Windows desktop programs built with C++, OpenGL, and GLUT. Both use a 20 × 20 grid.

| Program | What it does |
| --- | --- |
| Circle Rasterization | Takes a circle drawn with the mouse and highlights the grid points that represent its outline. |
| Best-Fit Circle | Takes selected grid points and calculates a circle that fits them. |

## Requirements

- Windows
- Visual Studio 2022 or Visual Studio Build Tools 2022 with **Desktop development with C++** and a Windows SDK
- The supplied `glut32.lib` and `glut32.dll` in the same folder as `Articulus.sln`

## Build and run

Open `Articulus.sln` in Visual Studio 2022, select **Release | Win32**, and choose **Build → Build Solution**.

If you use VS Code with Visual Studio Build Tools 2022 in the default location, run this from the project folder in PowerShell:

```powershell
& "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" .\Articulus.sln /p:Configuration=Release /p:Platform=Win32
```

Run either program from the same terminal:

```powershell
.\bin\CircleRasterization\Release\CircleRasterization.exe
.\bin\BestFitCircle\Release\BestFitCircle.exe
```

## Controls

| Program | Controls |
| --- | --- |
| Circle Rasterization | Press the left mouse button to set the center, drag to set the radius, and release to highlight the grid points. Start a new drag to clear the previous result. |
| Best-Fit Circle | Click a dot to select or deselect it. Press **G** to fit a circle and **C** to clear the grid. Select at least three dots that are not all on the same straight line. |
| Both | Press **Esc** to exit. |

## How the algorithms work

### Circle Rasterization

The mouse position is converted from window pixels to grid coordinates. This lets the circle center stay exactly where the user clicked, even between grid dots. The radius is the distance from the center to the current mouse position.

Each grid dot represents a square cell. The program calculates the nearest and farthest distances from the circle center to that cell. If the radius is between those distances, the circle touches or crosses the cell and its dot turns blue.

The thick blue circle shows the user's original circle. The two thin red circles share its center. Their radii are the minimum and maximum distances from the center to the highlighted dots.

### Best-Fit Circle

The program uses **algebraic least squares** to estimate a center and radius from the selected dots. It shifts the points by their average position, then solves a 2 × 2 system for the center. The fitted circle minimizes the sum of squared errors in the circle equation, so some selected dots can lie slightly off the outline.

If fewer than three dots are selected, or if all selected dots lie on a straight line, the program displays a message in the console.

## Project files

| File | Purpose |
| --- | --- |
| `Articulus.sln` | Visual Studio solution containing both projects |
| `main.cpp` | Starts the appropriate program |
| `Canvas.h` and `Canvas.cpp` | Window setup, drawing, and input callbacks |
| `MyCanvas.h` and `MyCanvas.cpp` | Grid, mouse and keyboard controls, and display logic |
| `Geometry.h` | Distance calculations, circle rasterization, and circle fitting |

## Verification

Both programs built on Windows in **Release | Win32** with zero warnings and zero errors. Manual checks covered drawing a circle, displaying the highlighted dots and red boundaries, selecting dots, fitting a circle, and clearing the grid.
