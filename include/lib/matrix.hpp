#pragma once

#include "nv/core/intdefs.h"
#include "nv/core/log.h"
namespace rad {

template <i32 DIM_X, i32 DIM_Y>
struct Mat {
  static_assert(DIM_X >= 1 && DIM_X <= 4 && DIM_Y >= 1 && DIM_Y <= 4,
                "Matrix DIM_X and DIM_Y must be in the range 1-4");

  static constexpr const i32 COUNT = DIM_X * DIM_Y;
  f32 data[COUNT];

  constexpr f32 at(i32 x, i32 y) const noexcept {
    isize i = x * DIM_X + y;

    if (i >= COUNT) [[unlikely]] {
      LOG_FATAL("index: %d at x: %d, y: %d would overflow count of %d", i, x, y, COUNT);
    }

    return this->data[i];
  }

  template <i32 X, i32 Y>
  constexpr f32 at() const noexcept {
    static_assert(X >= 0 && X < DIM_X, "X index should be >= 0 && < DIM_X (1-4, depending on matrix size)");
    static_assert(Y >= 0 && Y < DIM_Y, "Yindex should be >= 0 && < DIM_Y (1-4, depending on matrix size)");

    constexpr const i32 INDEX = (X * DIM_X) + Y;
    return this->data[INDEX];
  }

  template <i32 X, i32 Y>
  consteval f32 cget() const noexcept {
    return this->at<X, Y>();
  }

  constexpr f32& operator[](i32 index) const noexcept { return this->data[index]; }

  constexpr bool operator==(const Mat<DIM_X, DIM_Y>& other) const noexcept {
    if (this == &other) {
      return true;
    }
    for (i32 i = 0; i < COUNT; i++) {
      if (!iseq(this->data[i], other.data[i])) {
        return false;
      }
    }
    return true;
  }

  constexpr bool operator!=(const Mat<DIM_X, DIM_Y>& other) const noexcept { return !(*this == other); }

  constexpr Mat<DIM_X, DIM_Y> operator*(const Mat<DIM_X, DIM_Y>& other) const noexcept { (void)other; }
};

using Mat4 = Mat<4, 4>;
using Mat3 = Mat<3, 3>;
using Mat2 = Mat<2, 2>;
//
// struct Mat4 {
//   f32 data[4 * 4];
// };
//
}  // namespace rad
