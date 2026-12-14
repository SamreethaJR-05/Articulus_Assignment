# Articulus C++ assignment

Two Windows executables share the supplied Canvas, GLUT header and geometry code.

## Build and run

1. Extract this ZIP. Copy the original supplied `glut32.lib` and `glut32.dll` next to `Articulus.sln`.
2. Open the solution in Visual Studio 2022 with Desktop development with C++ and a Windows 10 or 11 SDK installed.
3. Select **Release | Win32**. Build the solution. The projects copy the supplied DLL next to each executable.
4. Open **bin/CircleRasterization/Release/CircleRasterization.exe** or **bin/BestFitCircle/Release/BestFitCircle.exe**.

## Controls

| Program | Controls |
| --- | --- |
| Circle Rasterization | Press and drag the left mouse button. The press sets the exact center. Release to highlight grid points and display the final circles. Start another drag to clear the previous result. |
| Best-fit Circle | Click near a gray or blue dot to toggle it. Press **G** to fit and **C** to clear. Three non-collinear points are required. Invalid selections produce a console message. |
| Both | Press **Esc** to quit. |

## Algorithms

### Circle rasterization

The grid uses coordinates 0 through 19. A uniform pixel scale and centered origin map between grid and window coordinates. Mouse coordinates are converted to fractional grid coordinates without rounding. On release, the radius is the Euclidean distance from the press position to the release position.

Each grid point represents its unit square of nearest positions. For each square, calculate the squared distance to its nearest and farthest positions from the circle center. The circle intersects the square exactly when its squared radius lies between those distances, inclusive. Highlight its grid point in that case. This method visits 400 squares once. It includes both nearest points on a tie and naturally clips the sample set at the finite grid.

The minimum and maximum distances from the circle center to highlighted points define the thin red inner and outer rings. A zero-length drag clears the previous result. When the circle misses every cell, only the original circle is shown.

### Circle fitting

In coordinates centered at the selected points’ mean, let q = x² + y². Fit the equation q ≈ 2cx·x + 2cy·y + k by algebraic least squares. Centering gives mean(x) = mean(y) = 0, so k = mean(q). The remaining two equations use sums of x², xy, y², xq and yq. Solve the 2 × 2 system for (cx, cy), add the mean back to the center, and recover the radius as sqrt(cx² + cy² + k).

The scale-relative determinant check rejects collinear or numerically degenerate samples. Fitting takes linear time in the number of selected points and uses constant space for the accumulated sums. The fit minimizes squared residuals in the circle equation. The optional ellipse fit is outside this submission.
