#pragma once

#include <cstddef>

#include "array.hpp"
#include "nv/core/attributes.h"
#include "nv/core/debug.h"
#include "nv/core/intdefs.h"
#include "nv/core/log.h"
#include "vec.hpp"

namespace rad::mat {

template <i32 COUNT>
using FloatArray = nv::array::Array<f32, COUNT>;

template <i32 DX, i32 DY>
struct Mat;

template <i32 ROW_INDEX, i32 DIM_X, i32 DIM_Y>
consteval FloatArray<DIM_Y> row_of(const Mat<DIM_X, DIM_Y>& self) noexcept;

template <i32 COL_INDEX, i32 DIM_X, i32 DIM_Y>
consteval FloatArray<DIM_X> col_of(const Mat<DIM_X, DIM_Y>& self) noexcept;

template <i32 DIM_X, i32 DIM_Y>
struct Mat {
  static constexpr const i32 DIM_X_MAX = 4;
  static constexpr const i32 DIM_Y_MAX = 4;

  static constexpr const i32 DIM_X_MIN = 1;
  static constexpr const i32 DIM_Y_MIN = 1;

  static constexpr const i32 DIMX = DIM_X;
  static constexpr const i32 DIMY = DIM_Y;

  static_assert(DIM_X >= DIM_X_MIN && DIM_X <= DIM_X_MAX && DIM_Y >= DIM_Y_MIN && DIM_Y <= DIM_Y_MAX,
                "Matrix DIM_X and DIM_Y must be in the range 1-4");

  static constexpr const i32 COUNT = DIM_X * DIM_Y;

  FloatArray<COUNT> data;

  // f32 data[COUNT];

  constexpr f32 at(i32 x, i32 y) const noexcept {
    isize i = x * DIM_X + y;

    if (i >= COUNT) [[unlikely]] {
      LOG_FATAL("index: %d at x: %d, y: %d would overflow count of %d", i, x, y, COUNT);
    }

    return this->data[i];
  }

  static constexpr Mat<DIM_X, DIM_Y> make(const nv::array::Array<f32, COUNT>& vals) noexcept { return {vals}; }

  // static consteval std::array<f32, DIM_X> row(i32 i) noexcept {
  //
  // }

  template <i32 X, i32 Y>
  static constexpr i32 index_of() noexcept {
    static_assert(X >= 0 && X < DIM_X, "X index should be >= 0 && < DIM_X (1-4, depending on matrix size)");
    static_assert(Y >= 0 && Y < DIM_Y, "Y index should be >= 0 && < DIM_Y (1-4, depending on matrix size)");

    constexpr const i32 INDEX = (X * DIM_X) + Y;
    return INDEX;
  }

  // static consteval i32 index_of(i32 x, i32 y) noexcept {
  //   static_assert(x >= 0 && x < DIM_X, "X index should be >= 0 && < DIM_X (1-4, depending on matrix size)");
  //   static_assert(y >= 0 && y < DIM_Y, "Y index should be >= 0 && < DIM_Y (1-4, depending on matrix size)");
  //
  //   static constexpr const i32 index = (x * DIM_X) + y;
  //   static_assert(index >= 0 && index < COUNT);
  //   return index;
  // }
  //
  template <i32 X, i32 Y>
  constexpr f32 at() const noexcept {
    constexpr i32 INDEX = Mat<X, Y>::index_of();
    constexpr f32 DATA = this->data.cget(INDEX);
    return DATA;
  }

  template <i32 X, i32 Y>
  consteval f32 cget() const noexcept {
    return this->at<X, Y>();
  }

  // constexpr Vec mul(const Vec& rhs) const noexcept {}

  constexpr f32& operator[](i32 index) noexcept { return this->data[index]; }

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

  template <typename Callback>
  constexpr void each_row(Callback func) noexcept {}

  // constexpr Vec operator*(const Vec& other) const noexcept {
  //   const Mat<DIM_X, DIM_Y>& self = *this;
  //   f32 result[DIM_Y] = {};
  //
  //   FloatArray<DIM_Y> a = row_of<0>(self);
  //
  //   FloatArray<DIM_Y> b= row_of<0>(self);
  //
  //   FloatArray<DIM_Y> c= row_of<0>(self);
  //
  //   FloatArray<DIM_Y> a = row_of<0>(self);
  //
  // }
};

using Mat4 = Mat<4, 4>;
using Mat3 = Mat<3, 3>;
using Mat2 = Mat<2, 2>;

template <i32 LEN>
constexpr FloatArray<LEN> get_row(const auto& self, i32 index) noexcept;

template <>
constexpr FloatArray<4> get_row(const Mat4& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 4, "index: %d is outside Mat4 row range! (0-4)", index);
  switch (index) {
    case 0: {
      return {
          self[Mat4::index_of<0, 0>()],
          self[Mat4::index_of<0, 1>()],
          self[Mat4::index_of<0, 2>()],
          self[Mat4::index_of<0, 3>()],
      };
    } break;
    case 1: {
      return {
          self[Mat4::index_of<1, 0>()],
          self[Mat4::index_of<1, 1>()],
          self[Mat4::index_of<1, 2>()],
          self[Mat4::index_of<1, 3>()],
      };

    } break;
    case 2: {
      return {
          self[Mat4::index_of<2, 0>()],
          self[Mat4::index_of<2, 1>()],
          self[Mat4::index_of<2, 2>()],
          self[Mat4::index_of<2, 3>()],
      };
    } break;
    case 3: {
      return {
          self[Mat4::index_of<3, 0>()],
          self[Mat4::index_of<3, 1>()],
          self[Mat4::index_of<3, 2>()],
          self[Mat4::index_of<3, 3>()],
      };
      default: {
        UNREACHABLE();
      } break;
    } break;
  }
}
template <>
constexpr FloatArray<3> get_row(const Mat3& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 3, "index: %d is outside Mat3 row range! (0-3)", index);
  switch (index) {
    case 0: {
      return {
          self[Mat4::index_of<0, 0>()],
          self[Mat4::index_of<0, 1>()],
          self[Mat4::index_of<0, 2>()],
      };
    } break;
    case 1: {
      return {
          self[Mat4::index_of<1, 0>()],
          self[Mat4::index_of<1, 1>()],
          self[Mat4::index_of<1, 2>()],
      };

    } break;
    case 2: {
      return {
          self[Mat4::index_of<2, 0>()],
          self[Mat4::index_of<2, 1>()],
          self[Mat4::index_of<2, 2>()],
      };
    } break;
    default: {
      UNREACHABLE();
    } break;
  }
}
template <>
constexpr FloatArray<2> get_row(const Mat2& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 2, "index: %d is outside Mat3 row range! (0-2)", index);
  switch (index) {
    case 0: {
      return {
          self[Mat4::index_of<0, 0>()],
          self[Mat4::index_of<0, 1>()],
      };
    } break;
    case 1: {
      return {
          self[Mat4::index_of<1, 0>()],
          self[Mat4::index_of<1, 1>()],
      };

    } break;
    default: {
      UNREACHABLE();
    } break;
  }
}

template <i32 LEN>
constexpr FloatArray<LEN> get_col(const auto& self, i32 index) noexcept;

template <>
constexpr FloatArray<4> get_col(const Mat4& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 4, "index: %d is outside Mat4 column range! (0-4)", index);
  switch (index) {
    case 0: {
      return {
          self[Mat4::index_of<0, 0>()],
          self[Mat4::index_of<1, 0>()],
          self[Mat4::index_of<2, 0>()],
          self[Mat4::index_of<3, 0>()],
      };
    } break;
    case 1: {
      return {
          self[Mat4::index_of<0, 1>()],
          self[Mat4::index_of<1, 1>()],
          self[Mat4::index_of<2, 1>()],
          self[Mat4::index_of<3, 1>()],
      };

    } break;
    case 2: {
      return {
          self[Mat4::index_of<0, 2>()],
          self[Mat4::index_of<1, 2>()],
          self[Mat4::index_of<2, 2>()],
          self[Mat4::index_of<3, 2>()],
      };
    } break;
    case 3: {
      return {
          self[Mat4::index_of<0, 3>()],
          self[Mat4::index_of<1, 3>()],
          self[Mat4::index_of<2, 3>()],
          self[Mat4::index_of<3, 3>()],
      };
      default: {
        UNREACHABLE();
      } break;
    } break;
  }
}
template <>
constexpr FloatArray<3> get_col(const Mat3& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 3, "index: %d is outside Mat3 column range! (0-3)", index);
  switch (index) {
    case 0: {
      return {
          self[Mat4::index_of<0, 0>()],
          self[Mat4::index_of<1, 0>()],
          self[Mat4::index_of<2, 0>()],
      };
    } break;
    case 1: {
      return {
          self[Mat4::index_of<0, 1>()],
          self[Mat4::index_of<1, 1>()],
          self[Mat4::index_of<2, 1>()],
      };

    } break;
    case 2: {
      return {
          self[Mat4::index_of<0, 2>()],
          self[Mat4::index_of<1, 2>()],
          self[Mat4::index_of<2, 2>()],
      };
    } break;
    case 3: {
      return {
          self[Mat4::index_of<0, 3>()],
          self[Mat4::index_of<1, 3>()],
          self[Mat4::index_of<2, 3>()],
      };
      default: {
        UNREACHABLE();
      } break;
    } break;
  }
}
template <>
constexpr FloatArray<2> get_col(const Mat2& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 2, "index: %d is outside Mat3 column range! (0-2)", index);

  switch (index) {
    case 0: {
      return {
          self[Mat4::index_of<0, 0>()],
          self[Mat4::index_of<1, 0>()],
      };
    } break;
    case 1: {
      return {
          self[Mat4::index_of<0, 1>()],
          self[Mat4::index_of<1, 1>()],
      };

    } break;
    case 2: {
      return {
          self[Mat4::index_of<0, 2>()],
          self[Mat4::index_of<1, 2>()],
      };
    } break;
    case 3: {
      return {
          self[Mat4::index_of<0, 3>()],
          self[Mat4::index_of<1, 3>()],
      };
      default: {
        UNREACHABLE();
      } break;
    } break;
  }
}

template <i32 I>
consteval FloatArray<4> row_of(const Mat4& self) noexcept {
  static_assert(I >= 0 && I < 4);

  switch (I) {
    case 0: {
      return {
          self.cget<0, 0>(),
          self.cget<0, 1>(),
          self.cget<0, 2>(),
          self.cget<0, 3>(),
      };
    } break;
    case 1: {
      return {
          self.cget<1, 0>(),
          self.cget<1, 1>(),
          self.cget<2, 2>(),
          self.cget<3, 3>(),
      };
    } break;
    case 2: {
      return {
          self.cget<2, 0>(),
          self.cget<2, 1>(),
          self.cget<2, 2>(),
          self.cget<2, 3>(),
      };
    } break;
    case 3: {
      return {
          self.cget<3, 0>(),
          self.cget<3, 1>(),
          self.cget<3, 2>(),
          self.cget<3, 3>(),
      };
      default: {
        UNREACHABLE();
      } break;
    } break;
  }
}

template <i32 I>
consteval FloatArray<4> col_of(const Mat4& self) noexcept {
  static_assert(I >= 0 && I < 4);

  switch (I) {
    case 0: {
      return {
          self.cget<0, 0>(),
          self.cget<1, 0>(),
          self.cget<2, 0>(),
          self.cget<3, 0>(),
      };
    } break;
    case 1: {
      return {
          self.cget<0, 1>(),
          self.cget<1, 1>(),
          self.cget<2, 1>(),
          self.cget<3, 1>(),
      };
    } break;
    case 2: {
      return {
          self.cget<0, 2>(),
          self.cget<1, 2>(),
          self.cget<2, 2>(),
          self.cget<3, 2>(),
      };
    } break;
    case 3: {
      return {
          self.cget<0, 3>(),
          self.cget<1, 3>(),
          self.cget<2, 3>(),
          self.cget<3, 3>(),
      };
      default: {
        UNREACHABLE();
      } break;
    } break;
  }
}

template <i32 I>
consteval FloatArray<3> row_of(const Mat3& self) noexcept {
  static_assert(I >= 0 && I < 3);

  switch (I) {
    case 0: {
      return {
          self.cget<0, 0>(),
          self.cget<0, 1>(),
          self.cget<0, 2>(),
      };
    } break;
    case 1: {
      return {
          self.cget<1, 0>(),
          self.cget<1, 1>(),
          self.cget<2, 2>(),
      };
    } break;
    case 2: {
      return {
          self.cget<2, 0>(),
          self.cget<2, 1>(),
          self.cget<2, 2>(),
      };
    } break;
    default: {
      UNREACHABLE();
    } break;
  }
}

template <i32 I>
consteval FloatArray<3> col_of(const Mat3& self) noexcept {
  static_assert(I >= 0 && I < 3);

  switch (I) {
    case 0: {
      return {
          self.cget<0, 0>(),
          self.cget<1, 0>(),
          self.cget<2, 0>(),
      };
    } break;
    case 1: {
      return {
          self.cget<0, 1>(),
          self.cget<1, 1>(),
          self.cget<2, 1>(),
      };
    } break;
    case 2: {
      return {
          self.cget<0, 2>(),
          self.cget<1, 2>(),
          self.cget<2, 2>(),
      };
    } break;
    default: {
      UNREACHABLE();
    } break;
  }
}

template <i32 I>
consteval FloatArray<2> row_of(const Mat2& self) noexcept {
  static_assert(I >= 0 && I < 2);

  switch (I) {
    case 0: {
      return {
          self.cget<0, 0>(),
          self.cget<0, 1>(),
      };
    } break;
    case 1: {
      return {
          self.cget<1, 0>(),
          self.cget<1, 1>(),
      };
    } break;
    default: {
      UNREACHABLE();
    } break;
  }
}

template <i32 I>
consteval FloatArray<2> col_of(const Mat2& self) noexcept {
  static_assert(I >= 0 && I < 2);

  switch (I) {
    case 0: {
      return {
          self.cget<0, 0>(),
          self.cget<1, 0>(),
      };
    } break;
    case 1: {
      return {
          self.cget<0, 1>(),
          self.cget<1, 1>(),
      };
    } break;
    default: {
      UNREACHABLE();
    } break;
  }
}

}  // namespace rad::mat
