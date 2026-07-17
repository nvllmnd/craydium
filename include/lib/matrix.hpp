#pragma once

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

template <i32 LEN>
constexpr FloatArray<LEN> get_row(const auto& self, i32 index) noexcept;

template <i32 LEN>
constexpr FloatArray<LEN> get_col(const auto& self, i32 index) noexcept;

template <i32 LEN>
constexpr Vec row_vec(const auto& self, i32 index) noexcept {
  const FloatArray<LEN> arr = get_row<LEN>(self, index);
  return Vec::from(arr);
}

template <i32 LEN>
constexpr Vec col_vec(const auto& self, i32 index) noexcept {
  const FloatArray<LEN> arr = get_col<LEN>(self, index);
  return Vec::from(arr);
}

template <i32 W, i32 H, i32 X, i32 Y>
constexpr i32 index_of() noexcept {
  constexpr const i32 I = (X * W) + Y;
  static_assert(I >= 0 && I < (W * H));
  return I;
}

template <i32 W, i32 H, i32 X, i32 Y>
consteval i32 index_of_ct() noexcept {
  constexpr const i32 I = (X * W) + Y;
  static_assert(I >= 0 && I < (W * H));
  return I;
}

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

  static consteval i32 len() noexcept { return DIM_X * DIM_Y; }

  // template<i32 X,
  // constexpr i32 index_of

  FloatArray<COUNT> data;

  // f32 data[COUNT];

  constexpr f32 at(i32 x, i32 y) const noexcept {
    isize i = x * DIM_X + y;

    if (i >= COUNT) [[unlikely]] {
      LOG_FATAL("index: %d at x: %d, y: %d would overflow count of %d", i, x, y, COUNT);
    }

    return this->data[i];
  }

  constexpr void set(f32 val, i32 x, i32 y) noexcept {
    f32* elem = this->index(x, y);
    *elem = val;
  }

  static constexpr Mat<DIM_X, DIM_Y> make(const nv::array::Array<f32, COUNT>& vals) noexcept { return {vals}; }

  constexpr f32* index(i32 x, i32 y) & noexcept {
    static constexpr const i32 LEN = Mat<DIM_X, DIM_Y>::len();
    const i32 i = (x * DIM_Y) + y;

    assert_debug(i >= 0 && i < LEN, "index: %d for 2d access at x: %d, y: %d would overflow matrix of length: %d", i, x,
                 y, LEN);

    return &this->data[i];
  }

  constexpr const f32* index(i32 x, i32 y) const& noexcept {
    static constexpr const i32 LEN = Mat<DIM_X, DIM_Y>::len();
    const i32 i = (x * DIM_Y) + y;

    assert_debug(i >= 0 && i < LEN, "index: %d for 2d access at x: %d, y: %d would overflow matrix of length: %d", i, x,
                 y, LEN);

    return &this->data[i];
  }

  constexpr const f32& index_ref(i32 x, i32 y) const noexcept {
    static constexpr const i32 LEN = Mat<DIM_X, DIM_Y>::len();
    const i32 i = (x * DIM_Y) + y;

    assert_debug(i >= 0 && i < LEN, "index: %d for 2d access at x: %d, y: %d would overflow matrix of length: %d", i, x,
                 y, LEN);

    return this->data[i];
  }

  template <i32 X, i32 Y>
  constexpr f32 at() const noexcept {
    constexpr i32 INDEX = rad::mat::index_of<DIM_X, DIM_Y, X, Y>();
    return this->data[INDEX];
  }

  template <i32 X, i32 Y>
  consteval f32 cget() const noexcept {
#define RAD_MATRIX_INDEX_OF rad::mat::index_of_ct<DIM_X, DIM_Y, X, Y>

    static_assert(RAD_MATRIX_INDEX_OF() >= 0 && RAD_MATRIX_INDEX_OF() < Mat<DIM_X, DIM_Y>::len());
    return this->data[RAD_MATRIX_INDEX_OF()];
#undef RAD_MATRIX_INDEX_OF
  }

  template <i32 X, i32 Y>
  constexpr f32 get() const noexcept {
#define RAD_MATRIX_INDEX_OF rad::mat::index_of<DIM_X, DIM_Y, X, Y>

    static_assert(RAD_MATRIX_INDEX_OF() >= 0 && RAD_MATRIX_INDEX_OF() < Mat<DIM_X, DIM_Y>::len());
    return this->data[RAD_MATRIX_INDEX_OF()];
#undef RAD_MATRIX_INDEX_OF
  }

  constexpr f32& operator[](i32 index) & noexcept { return this->data[index]; }

  constexpr const f32& operator[](i32 index) const& noexcept { return this->data[index]; }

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

  // constexpr Vec

  constexpr bool operator!=(const Mat<DIM_X, DIM_Y>& other) const noexcept { return !(*this == other); }

  // constexpr Mat<DIM_X, DIM_Y> operator*(const Mat<DIM_X, DIM_Y>& other) const noexcept { (void)other; }
};

using Mat4 = Mat<4, 4>;
using Mat3 = Mat<3, 3>;
using Mat2 = Mat<2, 2>;

constexpr Mat4 identity4() noexcept {
  return {
      1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f,
  };
}

constexpr Mat3 identity3() noexcept {
  return {
      1.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 1.f,
  };
}

constexpr Mat2 identity2() noexcept {
  return {
      1.f,
      0.f,
      0.f,
      1.f,
  };
}

template <i32 X, i32 Y, i32 DX, i32 DY>
constexpr f32 get(const Mat<DX, DY>& self) noexcept {
  constexpr const i32 I = (X * DY) + Y;
  static_assert(I >= 0 && I < self.len());
  return self.data[I];
}

template <i32 X, i32 Y, i32 DX, i32 DY>
consteval f32 cget(const Mat<DX, DY>& self) noexcept {
  constexpr const i32 I = (X * DY) + Y;
  static_assert(I >= 0 && I < self.len());
  return self.data[I];
}

constexpr Vec operator*(const Mat4& self, const Vec& rhs) noexcept {
  using namespace rad::mat;
  return {
      .x =
          (get<0, 0>(self) * rhs.x) + (get<0, 1>(self) * rhs.y) + (get<0, 2>(self) * rhs.z) + (get<0, 3>(self) * rhs.w),

      .y =
          (get<1, 0>(self) * rhs.x) + (get<1, 1>(self) * rhs.y) + (get<1, 2>(self) * rhs.z) + (get<1, 3>(self) * rhs.w),

      .z =
          (get<2, 0>(self) * rhs.x) + (get<2, 1>(self) * rhs.y) + (get<2, 2>(self) * rhs.z) + (get<2, 3>(self) * rhs.w),

      .w =
          (get<3, 0>(self) * rhs.x) + (get<3, 1>(self) * rhs.y) + (get<3, 2>(self) * rhs.z) + (get<3, 3>(self) * rhs.w),
  };
}

constexpr Mat4 operator*(const auto& self, const auto& rhs) noexcept {
  Mat4 result = {};

  for (i32 col = 0; col < 4; ++col) {
    for (i32 row = 0; row < 4; ++row) {
      *result.index(row, col) =
          (self.index_ref(row, 0) * rhs.index_ref(0, col)) + (self.index_ref(row, 1) * rhs.index_ref(1, col)) +
          (self.index_ref(row, 2) * rhs.index_ref(2, col)) + (self.index_ref(row, 3) * rhs.index_ref(3, col));
    }
  }
  return result;
}
template <>
constexpr FloatArray<4> get_row(const Mat4& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 4, "index: %d is outside Mat4 row range! (0-4)", index);
#define RAD_MATRIX_INDEX_OF(_x, _y) rad::mat::index_of<4, 4, _x, _y>()
  switch (index) {
    case 0: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 0)],
          self[RAD_MATRIX_INDEX_OF(0, 1)],
          self[RAD_MATRIX_INDEX_OF(0, 2)],
          self[RAD_MATRIX_INDEX_OF(0, 3)],
      };
    } break;
    case 1: {
      return {
          self[RAD_MATRIX_INDEX_OF(1, 0)],
          self[RAD_MATRIX_INDEX_OF(1, 1)],
          self[RAD_MATRIX_INDEX_OF(1, 2)],
          self[RAD_MATRIX_INDEX_OF(1, 3)],
      };

    } break;
    case 2: {
      return {
          self[RAD_MATRIX_INDEX_OF(2, 0)],
          self[RAD_MATRIX_INDEX_OF(2, 1)],
          self[RAD_MATRIX_INDEX_OF(2, 2)],
          self[RAD_MATRIX_INDEX_OF(2, 3)],
      };
    } break;
    case 3: {
      return {
          self[RAD_MATRIX_INDEX_OF(3, 0)],
          self[RAD_MATRIX_INDEX_OF(3, 1)],
          self[RAD_MATRIX_INDEX_OF(3, 2)],
          self[RAD_MATRIX_INDEX_OF(3, 3)],
      };
      default: {
        UNREACHABLE();
      } break;
    } break;
  }
#undef RAD_MATRIX_INDEX_OF
}

template <>
constexpr FloatArray<3> get_row(const Mat3& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 3, "index: %d is outside Mat3 row range! (0-3)", index);
#define RAD_MATRIX_INDEX_OF(_x, _y) rad::mat::index_of<3, 3, _x, _y>()
  switch (index) {
    case 0: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 0)],
          self[RAD_MATRIX_INDEX_OF(0, 1)],
          self[RAD_MATRIX_INDEX_OF(0, 2)],
      };
    } break;
    case 1: {
      return {
          self[RAD_MATRIX_INDEX_OF(1, 0)],
          self[RAD_MATRIX_INDEX_OF(1, 1)],
          self[RAD_MATRIX_INDEX_OF(1, 2)],
      };

    } break;
    case 2: {
      return {
          self[RAD_MATRIX_INDEX_OF(2, 0)],
          self[RAD_MATRIX_INDEX_OF(2, 1)],
          self[RAD_MATRIX_INDEX_OF(2, 2)],
      };
    } break;
    default: {
      UNREACHABLE();
    } break;
  }

#undef RAD_MATRIX_INDEX_OF
}

template <>
constexpr FloatArray<2> get_row(const Mat2& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 2, "index: %d is outside Mat2 row range! (0-2)", index);
#define RAD_MATRIX_INDEX_OF(_x, _y) rad::mat::index_of<2, 2, _x, _y>()
  switch (index) {
    case 0: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 0)],
          self[RAD_MATRIX_INDEX_OF(0, 1)],
      };
    } break;
    case 1: {
      return {
          self[RAD_MATRIX_INDEX_OF(1, 0)],
          self[RAD_MATRIX_INDEX_OF(1, 1)],
      };

    } break;

    default: {
      UNREACHABLE();
    } break;
  }

#undef RAD_MATRIX_INDEX_OF
}

template <>
constexpr FloatArray<4> get_col(const Mat4& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 4, "index: %d is outside Mat4 column range! (0-4)", index);

#define RAD_MATRIX_INDEX_OF(_x, _y) rad::mat::index_of<4, 4, _x, _y>()

  switch (index) {
    case 0: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 0)],
          self[RAD_MATRIX_INDEX_OF(1, 0)],
          self[RAD_MATRIX_INDEX_OF(2, 0)],
          self[RAD_MATRIX_INDEX_OF(3, 0)],
      };
    } break;
    case 1: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 1)],
          self[RAD_MATRIX_INDEX_OF(1, 1)],
          self[RAD_MATRIX_INDEX_OF(2, 1)],
          self[RAD_MATRIX_INDEX_OF(3, 1)],
      };

    } break;
    case 2: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 2)],
          self[RAD_MATRIX_INDEX_OF(1, 2)],
          self[RAD_MATRIX_INDEX_OF(2, 2)],
          self[RAD_MATRIX_INDEX_OF(3, 2)],
      };
    } break;
    case 3: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 3)],
          self[RAD_MATRIX_INDEX_OF(1, 3)],
          self[RAD_MATRIX_INDEX_OF(2, 3)],
          self[RAD_MATRIX_INDEX_OF(3, 3)],
      };

    } break;

    default: {
      UNREACHABLE();
    } break;
  }
#undef RAD_MATRIX_INDEX_OF
}

template <>
constexpr FloatArray<3> get_col(const Mat3& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 3, "index: %d is outside Mat4 column range! (0-3)", index);

#define RAD_MATRIX_INDEX_OF(_x, _y) rad::mat::index_of<3, 3, _x, _y>()

  switch (index) {
    case 0: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 0)],
          self[RAD_MATRIX_INDEX_OF(1, 0)],
          self[RAD_MATRIX_INDEX_OF(2, 0)],
      };
    } break;
    case 1: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 1)],
          self[RAD_MATRIX_INDEX_OF(1, 1)],
          self[RAD_MATRIX_INDEX_OF(2, 1)],
      };

    } break;
    case 2: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 2)],
          self[RAD_MATRIX_INDEX_OF(1, 2)],
          self[RAD_MATRIX_INDEX_OF(2, 2)],
      };
    } break;

    default: {
      UNREACHABLE();
    } break;
  }
#undef RAD_MATRIX_INDEX_OF
}

template <>
constexpr FloatArray<2> get_col(const Mat2& self, i32 index) noexcept {
  assert_debug(index >= 0 && index < 2, "index: %d is outside Mat2 column range! (0-2)", index);

#define RAD_MATRIX_INDEX_OF(_x, _y) rad::mat::index_of<3, 3, _x, _y>()

  switch (index) {
    case 0: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 0)],
          self[RAD_MATRIX_INDEX_OF(1, 0)],
      };
    } break;
    case 1: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 1)],
          self[RAD_MATRIX_INDEX_OF(1, 1)],
      };

    } break;
    case 2: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 2)],
          self[RAD_MATRIX_INDEX_OF(1, 2)],
      };
    } break;
    case 3: {
      return {
          self[RAD_MATRIX_INDEX_OF(0, 3)],
          self[RAD_MATRIX_INDEX_OF(1, 3)],
      };

    } break;

    default: {
      UNREACHABLE();
    } break;
  }
#undef RAD_MATRIX_INDEX_OF
}

template <i32 I>
consteval FloatArray<4> row_of(const Mat4& self) noexcept {
  static_assert(I >= 0 && I < 4);

  switch (I) {
    case 0: {
      return {
          cget<0, 0>(self),
          cget<0, 1>(self),
          cget<0, 2>(self),
          cget<0, 3>(self),
      };
    } break;
    case 1: {
      return {
          cget<1, 0>(self),
          cget<1, 1>(self),
          cget<2, 2>(self),
          cget<3, 3>(self),
      };
    } break;
    case 2: {
      return {
          cget<2, 0>(self),
          cget<2, 1>(self),
          cget<2, 2>(self),
          cget<2, 3>(self),
      };
    } break;
    case 3: {
      return {
          cget<3, 0>(self),
          cget<3, 1>(self),
          cget<3, 2>(self),
          cget<3, 3>(self),
      };

    } break;

    default: {
      UNREACHABLE();
    } break;
  }
}

template <i32 I>
consteval FloatArray<4> col_of(const Mat4& self) noexcept {
  static_assert(I >= 0 && I < 4);

  switch (I) {
    case 0: {
      return {
          cget<0, 0>(self),
          cget<1, 0>(self),
          cget<2, 0>(self),
          cget<3, 0>(self),
      };
    } break;
    case 1: {
      return {
          cget<0, 1>(self),
          cget<1, 1>(self),
          cget<2, 1>(self),
          cget<3, 1>(self),
      };
    } break;
    case 2: {
      return {
          cget<0, 2>(self),
          cget<1, 2>(self),
          cget<2, 2>(self),
          cget<3, 2>(self),
      };
    } break;
    case 3: {
      return {
          cget<0, 3>(self),
          cget<1, 3>(self),
          cget<2, 3>(self),
          cget<3, 3>(self),
      };

    } break;

    default: {
      UNREACHABLE();
    } break;
  }
}

template <i32 I>
consteval FloatArray<3> row_of(const Mat3& self) noexcept {
  static_assert(I >= 0 && I < 3);

  switch (I) {
    case 0: {
      return {
          cget<0, 0>(self),
          cget<0, 1>(self),
          cget<0, 2>(self),
      };
    } break;
    case 1: {
      return {
          cget<1, 0>(self),
          cget<1, 1>(self),
          cget<2, 2>(self),
      };
    } break;
    case 2: {
      return {
          cget<2, 0>(self),
          cget<2, 1>(self),
          cget<2, 2>(self),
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
          cget<0, 0>(self),
          cget<1, 0>(self),
          cget<2, 0>(self),
      };
    } break;
    case 1: {
      return {
          cget<0, 1>(self),
          cget<1, 1>(self),
          cget<2, 1>(self),
      };
    } break;
    case 2: {
      return {
          cget<0, 2>(self),
          cget<1, 2>(self),
          cget<2, 2>(self),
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
          cget<0, 0>(self),
          cget<0, 1>(self),
      };
    } break;
    case 1: {
      return {
          cget<1, 0>(self),
          cget<1, 1>(self),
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
          cget<0, 0>(self),
          cget<1, 0>(self),
      };
    } break;
    case 1: {
      return {
          cget<0, 1>(self),
          cget<1, 1>(self),
      };
    } break;

    default: {
      UNREACHABLE();
    } break;
  }
}

template <typename Callback, i32 DIM_X, i32 DIM_Y>
constexpr void each_row(const Mat<DIM_X, DIM_Y>& self, Callback func) noexcept {
  for (i32 i = 0; i < DIM_Y; ++i) {
    const FloatArray<DIM_Y> row = get_row<DIM_Y>(self, i);
    const FloatArray<DIM_Y>& rref = row;

    const bool result = func(rref);
    if (!result) {
      return;
    }
  }
}

template <typename Callback, i32 DIM_X, i32 DIM_Y>
constexpr void each_col(const Mat<DIM_X, DIM_Y>& self, Callback func) noexcept {
  for (i32 i = 0; i < DIM_X; ++i) {
    const FloatArray<DIM_X> row = get_row<DIM_X>(self, i);
    const FloatArray<DIM_X>& rref = row;

    const bool result = func(rref);
    if (!result) {
      return;
    }
  }
}

}  // namespace rad::mat
