#pragma once
#include "Canvas.h"
#include "Geometry.h"
#include <array>

class MyCanvas : public Canvas
{
public:
    explicit MyCanvas(bool rasterize);
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    enum { GridSize = 20, GridCount = GridSize * GridSize };
    Point gridPoint(int index) const;
    Point toGrid(Point pixel) const;
    Point toPixel(Point point) const;
    double spacing() const;
    void drawGridCircle(const Circle& circle, bool bound);
    void finishRaster();
    void selectPoint(Point pixel);

    const bool rasterize_;
    std::array<bool, GridCount> selected_;
    bool dragging_ = false;
    bool showCircle_ = false;
    bool showBounds_ = false;
    Circle circle_ = {};
    double inner_ = 0;
    double outer_ = 0;
};
