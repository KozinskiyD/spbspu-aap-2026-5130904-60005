#include "shapes/ellipse.hpp"
#include <cmath>

namespace kozinskiy
{
  Ellipse::Ellipse(point_t center, double radiusX, double radiusY):
    center_(center),
    radiusX_(radiusX),
    radiusY_(radiusY)
  {
    if (!(std::isfinite(radiusX) && radiusX > 0 && std::isfinite(radiusY) && radiusY > 0))
    {
      throw ShapeError("Invalid ellipse dimensions");
    }
  }

  double Ellipse::getArea() const
  {
    return std::acos(-1.0) * radiusX_ * radiusY_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2 * radiusX_, 2 * radiusY_, center_};
  }

  void Ellipse::move(point_t position)
  {
    center_ = position;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0)
    {
      throw ShapeError("Scale factor must be finite and positive");
    }
    radiusX_ *= factor;
    radiusY_ *= factor;
  }
}
