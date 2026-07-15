#pragma once

#include "lib/vec.hpp"
#include "nv/core/constants.h"
#include "nv/core/intdefs.h"
#include "nv/cxx/slice.hpp"

namespace rad {

struct Ppm {
  static constexpr const char* magic() { return "P3"; }
  static constexpr usize color_min() { return 0; }
  static constexpr usize color_max() { return UINT8_MAX; }

  static constexpr usize line_max_chars() { return 70; }

  i32 width, height;
};

/// @brief Surface of pixels (as color [Vec]s)
/// @details owns its surface, caller should make sure [Canvas::destroy] is called when they are
/// dont using it
struct Canvas {
  i32 width, height;
  V3* surface;

  static Canvas make(i32 width, i32 height) noexcept;
  static void destroy(Canvas* self) noexcept;

  constexpr usize len() const noexcept { return this->width * this->height; }

  nv::slice::Slice<const V3> slice() const noexcept {
    return nv::slice::Slice<const V3>::make_unchecked(this->surface, this->surface + this->len());
  }

  inline nv::slice::Slice<V3> mut_slice() noexcept {
    return nv::slice::Slice<V3>::make_unchecked(this->surface, this->surface + this->len());
  }

  bool put(i32 x, i32 y, V3 color) noexcept;

  inline bool put_pixel(i32 x, i32 y, V3 color) noexcept { return put(x, y, color); }

  void save_as_ppm(const char* filepath) noexcept;

  nv::slice::Str render() const noexcept;

  static constexpr usize color_min() { return 0; }
  static constexpr usize color_max() { return UINT8_MAX; }
};

}  // namespace rad
