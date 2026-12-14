#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

struct Point { double x, y; };
struct Circle { Point center; double radius; };

inline double distance(Point a, Point b)
{
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

// Each lattice point owns the square of positions nearest to it.
inline bool intersectsCell(const Circle& circle, Point gridPoint)
{
    const double dx = std::abs(gridPoint.x - circle.center.x);
    const double dy = std::abs(gridPoint.y - circle.center.y);
    const double nearX = (std::max)(dx - 0.5, 0.0);
    const double nearY = (std::max)(dy - 0.5, 0.0);
    const double farX = dx + 0.5;
    const double farY = dy + 0.5;
    const double r2 = circle.radius * circle.radius;
    return nearX * nearX + nearY * nearY <= r2 &&
           r2 <= farX * farX + farY * farY;
}

inline bool fitCircle(const std::vector<Point>& points, Circle& result)
{
    if (points.size() < 3)
        return false;

    Point mean = {0, 0};
    for (const Point& point : points) {
        mean.x += point.x;
        mean.y += point.y;
    }
    const double count = static_cast<double>(points.size());
    mean.x /= count;
    mean.y /= count;

    // Centering eliminates the constant from the two normal equations.
    double xx = 0, xy = 0, yy = 0, xq = 0, yq = 0;
    for (const Point& point : points) {
        const double x = point.x - mean.x;
        const double y = point.y - mean.y;
        const double q = x * x + y * y;
        xx += x * x;
        xy += x * y;
        yy += y * y;
        xq += x * q;
        yq += y * q;
    }

    const double determinant = xx * yy - xy * xy;
    const double scale = xx + yy;
    if (determinant <= 1e-12 * scale * scale)
        return false;

    const double cx = (yy * xq - xy * yq) / (2 * determinant);
    const double cy = (xx * yq - xy * xq) / (2 * determinant);
    result.center = {mean.x + cx, mean.y + cy};
    result.radius = std::sqrt(cx * cx + cy * cy + scale / count);
    return true;
}
