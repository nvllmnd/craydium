#pragma once

#include "matrix.hpp"
#include "nv/core/debug.h"
#include "nv/core/intdefs.h"

namespace rad::mat {

template <i32 ROWS, i32 COLS>
constexpr f32 cofactor(const Mat<ROWS, COLS>& self, i32 row, i32 col) noexcept;

template <i32 ROWS, i32 COLS>
constexpr f32 determinant(const Mat<ROWS, COLS>& self) noexcept {
  f32 det = 0.f;
  for (i32 i = 0; i < COLS; ++i) {
    det += self.index(0, i) * cofactor(self, 0, i);
  }
  return det;
}

template <>
constexpr f32 determinant(const Mat2& self) noexcept {
  const f32 ad = self[0] * self[3];
  const f32 bc = self[1] * self[2];
  return ad - bc;
}

template <i32 DX, i32 DY>
constexpr f32 cofactor(const Mat<DX, DY>& self, i32 row, i32 col) noexcept {
  const f32 m = minor(self, row, col);
  return row + col % 2 == 0 ? m : -m;
}

template <i32 ROWS, i32 COLS>
constexpr Mat<ROWS - 1, COLS - 1> submatrix(const Mat<ROWS, COLS>& self, i32 row, i32 col) noexcept {
  static constexpr const i32 RES_ROWS = ROWS - 1;
  static constexpr const i32 RES_COLS = COLS - 1;
  static constexpr const i32 RESULT_COUNT = Mat<RES_ROWS, RES_COLS>::COUNT;

  using Submatrix = Mat<RES_ROWS, RES_COLS>;

  Submatrix result = {};
  i32 res_index = 0;

  for (i32 i = 0; i < ROWS; ++i) {
    if (i == row) {
      continue;
    }

    for (i32 j = 0; j < COLS; j++) {
      if (j == col) {
        continue;
      }
      assert_debug(res_index < RESULT_COUNT,
                   "Logic for getting %d x %d submatrix from source %d x %d matrix is incorrect! res_index (%d) would "
                   "overflow since result matrix only has a count of: %d",
                   ROWS, COLS, res_index, Submatrix::COUNT);

      result[res_index] = *self.index(i, j);
      res_index += 1;
    }
  }

  return result;
}

template <i32 ROWS, i32 COLS>
constexpr f32 minor(const Mat<ROWS, COLS>& self, i32 row, i32 col) noexcept {
  const auto sub = submatrix(self, row, col);
  return determinant(sub);
}

template <i32 ROWS, i32 COLS>
constexpr Mat<ROWS, COLS> inverse(const Mat<ROWS, COLS>& self) noexcept {
  Mat<ROWS, COLS> result = {};
  for (i32 row = 0; row < ROWS; ++row) {
    for (i32 col = 0; col < COLS; ++col) {
      const f32 co = cofactor(self, row, col);
      const f32 det = determinant(self);

      // transpose inline
      result.set(co / det, col, row);
    }
  }
  return result;
}

}  // namespace rad::mat
