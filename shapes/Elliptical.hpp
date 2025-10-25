#ifndef ELLIPTICAL_HPP
#define ELLIPTICAL_HPP

#include <concepts>
#include <memory>
#include <utility>

template <class E>
concept Elliptical = requires(const E& e) {
  { e.major_axis() } -> std::same_as<float>;
  { e.minor_axis() } -> std::same_as<float>;
  { e.to_string() } -> std::same_as<std::string>;
};

class DynElliptical {
  struct VTable {
    float (*major_axis)(const void*);
    float (*minor_axis)(const void*);
    std::string (*to_string)(const void*);
  };
  template <class E>
  static constexpr VTable V_TABLE = {
    [](const void* ptr) { return ((const E*)ptr)->major_axis(); },
    [](const void* ptr) { return ((const E*)ptr)->minor_axis(); },
    [](const void* ptr) { return ((const E*)ptr)->to_string(); },
  };

  std::unique_ptr<void, void (*)(void*)> elliptical;
  const VTable* v_table;

public:
  template <Elliptical E, class... Args>
  DynElliptical(std::in_place_type_t<E>, Args&&... args) :
    elliptical(
      new E(std::forward<Args>(args)...),
      [](void* ptr) -> void { delete (E*)ptr; }
    ),
    v_table(&V_TABLE<E>) {}

  float major_axis() const {
    return v_table->major_axis(elliptical.get());
  }
  float minor_axis() const {
    return v_table->minor_axis(elliptical.get());
  }
  std::string to_string() const {
    return "DynElliptical { " + v_table->to_string(elliptical.get()) + "}";
  }
};
static_assert(Elliptical<DynElliptical>, "DynElliptical should be Elliptical");

#endif
