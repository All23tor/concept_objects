#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include <algorithm>
#include <format>

struct Ellipse {
  float width, height;

  float major_axis() const {
    return std::max(width, height);
  }
  float minor_axis() const {
    return std::min(width, height);
  }
  std::string to_string() const {
    return std::format(
      "Ellipse : {{ width : {}, height : {} }}", width, height
    );
  }
};

#endif
