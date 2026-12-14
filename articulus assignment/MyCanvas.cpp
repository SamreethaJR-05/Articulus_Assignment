#include "MyCanvas.h"
#include <cstdlib>
#include <iostream>

MyCanvas::MyCanvas(bool rasterize)
    : rasterize_(rasterize), selected_()
{
    if (rasterize_)
        std::cout << "Drag with the left mouse button to draw a circle. Esc quits.\n";
    else
        std::cout << "Click points to toggle. G fits a circle, C clears, Esc quits.\n";
}

Point MyCanvas::gridPoint(int index) const
{
    return {double(index % GridSize), double(index / GridSize)};
}

double MyCanvas::spacing() const
{
    return (std::max)(1.0, 0.9 * (std::min)(_width, _height) / (GridSize - 1));
}

Point MyCanvas::toGrid(Point pixel) const
{
    const double middle = (GridSize - 1) / 2.0;
    return {(pixel.x - _width / 2.0) / spacing() + middle,
            (pixel.y - _height / 2.0) / spacing() + middle};
}

Point MyCanvas::toPixel(Point point) const
{
    const double middle = (GridSize - 1) / 2.0;
    return {_width / 2.0 + (point.x - middle) * spacing(),
            _height / 2.0 + (point.y - middle) * spacing()};
}

void MyCanvas::drawGridCircle(const Circle& circle, bool bound)
{
    const Point center = toPixel(circle.center);
    glLineWidth(bound ? 1.0f : 3.0f);
    drawCircle(center.x, center.y, circle.radius * spacing(),
               bound ? 210 : 0, bound ? 0 : 70, bound ? 0 : 220);
}

void MyCanvas::display()
{
    clear();
    glPointSize(static_cast<GLfloat>((std::min)(8.0, 0.55 * spacing())));
    for (int i = 0; i < GridCount; ++i) {
        const Point pixel = toPixel(gridPoint(i));
        drawPoint(static_cast<GLint>(std::round(pixel.x)),
                  static_cast<GLint>(std::round(pixel.y)),
                  selected_[i] ? 0 : 145, selected_[i] ? 70 : 145,
                  selected_[i] ? 220 : 145);
    }
    if (showCircle_) {
        drawGridCircle(circle_, false);
        if (showBounds_) {
            drawGridCircle({circle_.center, inner_}, true);
            drawGridCircle({circle_.center, outer_}, true);
        }
        glLineWidth(1.0f);
    }
    swapBuffers();
}

void MyCanvas::finishRaster()
{
    for (int i = 0; i < GridCount; ++i) {
        const Point point = gridPoint(i);
        selected_[i] = intersectsCell(circle_, point);
        if (!selected_[i])
            continue;
        const double d = distance(circle_.center, point);
        inner_ = showBounds_ ? (std::min)(inner_, d) : d;
        outer_ = showBounds_ ? (std::max)(outer_, d) : d;
        showBounds_ = true;
    }
}

void MyCanvas::selectPoint(Point pixel)
{
    const Point click = toGrid(pixel);
    const int x = static_cast<int>(std::round(click.x));
    const int y = static_cast<int>(std::round(click.y));
    if (x < 0 || x >= GridSize || y < 0 || y >= GridSize)
        return;

    const int index = y * GridSize + x;
    if (distance(click, gridPoint(index)) <= 0.4) {
        selected_[index] = !selected_[index];
        showCircle_ = false;
        refresh();
    }
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    const Point pixel = {double(x), double(y)};
    if (!rasterize_) {
        if (state == GLUT_DOWN)
            selectPoint(pixel);
        return;
    }

    if (state == GLUT_DOWN) {
        selected_.fill(false);
        showBounds_ = false;
        showCircle_ = false;
        circle_ = {toGrid(pixel), 0.0};
        dragging_ = true;
    } else if (state == GLUT_UP && dragging_) {
        onMouseMotion(x, y);
        dragging_ = false;
        if (showCircle_)
            finishRaster();
    }
    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (dragging_) {
        circle_.radius = distance(circle_.center, toGrid({double(x), double(y)}));
        showCircle_ = circle_.radius > 0;
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == 27)
        std::exit(0);
    if (rasterize_)
        return;

    if (key == 'c' || key == 'C') {
        selected_.fill(false);
        showCircle_ = false;
    } else if (key == 'g' || key == 'G') {
        std::vector<Point> points;
        for (int i = 0; i < GridCount; ++i) {
            if (selected_[i])
                points.push_back(gridPoint(i));
        }
        showCircle_ = fitCircle(points, circle_);
        if (!showCircle_)
            std::cout << "Select at least three non-collinear grid points.\n";
    }
    refresh();
}
