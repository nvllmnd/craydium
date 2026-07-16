#pragma once

#include <cassert>
#include <cstdlib>
#include <type_traits>

#include "nv/core/attributes.h"
#include "nv/core/intdefs.h"
#include "nv/cxx/opt.hpp"
#include "nv/cxx/ptr.hpp"
#include "nv/cxx/slice.hpp"

struct StringPad;

namespace rad {




// TODO: Add these types to libnv for C++ implementations

static constexpr usize stringlen(const char* str, isize upper_bound) noexcept {
  if (!str) [[unlikely]] {
    return upper_bound;
  }

  const isize bound = upper_bound - 1;

  for (i32 i = 0; i < bound; i++) {
    if (str[i] == '\0') [[unlikely]] {
      return i + 1;
    }
  }

  return upper_bound;
}

// sanity check
static_assert(std::is_standard_layout_v<nv::ptr::Ptr<byte>> && std::is_trivial_v<nv::ptr::Ptr<byte>>);
static constexpr usize stringlen(const char* str) noexcept { return stringlen(str, INT32_MAX); }

static constexpr const f32 EPSILON = 0.00001;

constexpr bool iseq(f32 lhs, f32 rhs) noexcept { return std::abs(lhs - rhs) < EPSILON; }

template <typename T>
constexpr nv::opt::Opt<T*> index2d(nv::slice::Slice<T> array, isize width, isize x, isize y) {
  using namespace nv::opt;
  T* ptr = array.index_flat(width, x, y);
  if (ptr) [[likely]] {
    return Some(ptr);
  }
  return None<T*>();
}

static inline nv::opt::Opt<usize> try_strlen(const char* str, isize upper_bound) noexcept {
  using namespace nv::opt;
  const usize len = stringlen(str, upper_bound);
  if (len == static_cast<usize>(upper_bound)) [[unlikely]] {
    return Opt<usize>::none();
  }
  return Opt<usize>::some(len);
}
static inline nv::opt::Opt<usize> try_strlen(const char* str) noexcept { return try_strlen(str, INT32_MAX); }

RETURNS_NON_NULL
StringPad* scratchpad() noexcept;

}  // namespace rad
