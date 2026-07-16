#pragma once

// TODO: move to libnv when done and verified it works (at compile time AND runtime ;D)
#include <cstddef>
#include <cstring>

#include "nv/core/debug.h"
#include "nv/core/intdefs.h"
#include "nv/core/log.h"
#include "nv/cxx/slice.hpp"

namespace nv::array {

/// @brief liteweight C-style array wrapper type
/// @details similar to, and influenced by std::array
template <typename T, i32 N>
struct Array {
  T data[N];

  static consteval Array<T, N> zeroed() noexcept { return {}; }

  /// @brief compile time index
  consteval T* get(i32 index) & noexcept {
    static_assert(index >= 0 && index < N);
    return &this->data[index];
  }

  /// @brief compile time index
  consteval const T& cget(i32 index) const& noexcept {
    static_assert(index >= 0 && index < N);
    return this->data[index];
  }

  /// @brief compile time index
  template <i32 I>
  constexpr const T& cget() const& noexcept {
    static_assert(I >= 0 && I < N);
    return this->data[I];
  }

  /// @brief runtime checked version of get
  constexpr T* at(i32 index) & noexcept {
    if (index < 0 || index > N) [[unlikely]] {
      LOG_FATAL("index: %d is outside the range of Array of Size: %d", index, N);
    }
    return &this->data[index];
  }

  /// @brief runtime checked version of get
  constexpr const T& at(i32 index) const& noexcept {
    if (index < 0 || index > N) [[unlikely]] {
      LOG_FATAL("index: %d is outside the range of Array of Size: %d", index, N);
    }
    return &this->data[index];
  }

  /// @brief only asserts index in debug builds, otherwise
  /// no checking on given index is done.
  /// @details providing an index outside the range of this array (in release builds) is UB
  constexpr T& operator[](std::ptrdiff_t index) & noexcept {
    assert_debug(index >= 0 && index < N, "index: %li is outside the range of Array of Size: %d", index, N);
    return this->data[index];
  }

  /// @brief only asserts index in debug builds, otherwise
  /// no checking on given index is done.
  /// @details providing an index outside the range of this array (in release builds) is UB
  constexpr const T& operator[](std::ptrdiff_t index) const& noexcept {
    assert_debug(index >= 0 && index < N, "index: %li is outside the range of Array of Size: %d", index, N);
    return this->data[index];
  }

  constexpr bool operator==(const Array<T, N>& other) const noexcept {
    if (this == &other) {
      return true;
    }

    for (i32 i = 0; i < N; i++) {
      if (this->data[i] != other.data[i]) {
        return false;
      }
    }
    return true;
  }

  constexpr bool operator!=(const Array<T, N>& other) const noexcept { return !(*this == other); }

  constexpr T* begin() noexcept { return this->data; }
  constexpr T* end() noexcept { return this->begin() + N; }

  constexpr const T* cbegin() const noexcept { return this->data; }
  constexpr const T* cend() const noexcept { return this->begin() + N; }

  consteval i32 size() const noexcept { return N; }
  consteval bool is_empty() const noexcept { return N <= 0; }

  constexpr slice::Slice<const T> as_slice() const noexcept {
    return slice::Slice<const T>::make(this->cbegin(), this->cend());
  }
  constexpr slice::Slice<T> as_mut_slice() noexcept { return slice::Slice<T>::make(this->begin(), this->end()); }

  void fill(T val) noexcept {
    for (auto it = this->begin(), end = this->cend(); it != end; ++it) {
      *it = val;
    }
  }

  void fill_zeroed() noexcept {
    for (T* it : *this) {
      *it = {};
    }
  }
};

template <i32 I, typename T, i32 N>
constexpr const T& cget(const Array<T, N>& self) noexcept {
  static_assert(I >= 0 && I < self.size());
  return self.data[I];
}

template <typename T, i32 N>
consteval const T& cget(const Array<T, N>& self, i32 index) noexcept {
  return cget<index, T, N>(self);
}

template <i32 N>
using FloatArray = Array<f32, N>;

using Fvec4 = FloatArray<4>;
using Fvec3 = FloatArray<3>;
using Fvec2 = FloatArray<2>;

}  // namespace nv::array
