#include "shapes/Circle.hpp"
#include "shapes/Ellipse.hpp"
#include "shapes/Elliptical.hpp"
#include <numbers>
#include <print>
#include <utility>

template <Elliptical E>
float elliptical_area(E&& e) {
  return e.major_axis() * e.minor_axis() * std::numbers::pi;
}

template <Elliptical E>
void elliptical_info(E&& e) {
  std::println("{} with area = {}", e.to_string(), elliptical_area(e));
}

int main() {
  Circle c{3.0f};
  Ellipse e{4.0f, 2.0f};

  std::println("--- Static concept usage ---");
  elliptical_info(c);
  elliptical_info(e);

  std::println("--- Dynamic (type-erased) usage ---");
  DynElliptical dyn_circle{std::in_place_type<Circle>, 3.0f};
  DynElliptical dyn_ellipse{std::in_place_type<Ellipse>, 5.0f, 2.0f};
  DynElliptical dyn_dyn_cricle{
    std::in_place_type<DynElliptical>, std::in_place_type<Circle>, 3.0f
  };

  elliptical_info(dyn_circle);
  elliptical_info(dyn_ellipse);
  elliptical_info(dyn_dyn_cricle);

  return 0;
}
