#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include <format>

struct Circle {
  float radius;

  float major_axis() const {
    return radius;
  }
  float minor_axis() const {
    return radius;
  }
  std::string to_string() const {
    return std::format("Circle: {{ radius : {} }}", radius);
  }
};

#endif
