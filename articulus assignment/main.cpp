#include "MyCanvas.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
#ifdef CIRCLE_FIT
    MyCanvas* canvas = new MyCanvas(false);
    canvas->create(600, 600, "Best-fit Circle | Click points, G to fit, C to clear");
#else
    MyCanvas* canvas = new MyCanvas(true);
    canvas->create(600, 600, "Circle Rasterization | Click and drag");
#endif
    glutMainLoop();
    return 0;
}
