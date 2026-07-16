#pragma once

#include <algorithm>
#include <cmath>
#include <variant>

#include "array.hpp"
#include "lib/common.h"
#include "nv/core/intdefs.h"

namespace rad {

struct V3 {
  f32 x, y, z;

  /// @brief byte range (0 - 255) conversion to f32 range (0.0f - 1.0f)
  /// @details for f32 to byte conversion, @see [color]
  static constexpr V3 from_color(u8 r, u8 g, u8 b) noexcept {
    // NOTE: algo for conversion from 0 - 255 taken from
    // http://eastfarthing.com/blog/2015-12-19-color/
    return {
        .x = (r + 0.5f) / 256.f,
        .y = (g + 0.5f) / 256.f,
        .z = (b + 0.5f) / 256.f,
    };
  }

  constexpr f32 xa() const noexcept { return this->x; }
  constexpr f32 yb() const noexcept { return this->y; }
  constexpr f32 zc() const noexcept { return this->z; }

  constexpr f32 r() const noexcept { return this->x; }

  static constexpr V3 red() noexcept { return {.x = 1.0, .y = 0., .z = 0.}; }
  static constexpr V3 green() noexcept { return {.x = 0.f, .y = 1.f, .z = 0.}; }

  static constexpr V3 blue() noexcept { return {.x = 0.f, .y = 0.f, .z = 1.f}; }

  constexpr f32 g() const noexcept { return this->y; }

  constexpr f32 b() const noexcept { return this->z; }

  /// @brief x squared
  constexpr f32 xx() const noexcept { return this->x * this->x; }

  /// @brief y squared
  constexpr f32 yy() const noexcept { return this->y * this->y; }

  /// @brief z squared
  constexpr f32 zz() const noexcept { return this->z * this->z; }

  static constexpr V3 make(f32 x, f32 y, f32 z) noexcept { return {.x = x, .y = y, .z = z}; }

  static constexpr V3 color(f32 r, f32 g, f32 b) noexcept { return {.x = r, .y = g, .z = b}; }

  constexpr bool operator==(const V3& rhs) const noexcept {
    if (this == &rhs) {
      return true;
    }
    return iseq(this->x, rhs.x) && iseq(this->y, rhs.y) && iseq(this->z, rhs.z);
  }

  constexpr bool operator!=(const V3& rhs) const noexcept { return !(*this == rhs); }

  constexpr V3 operator+(const V3& rhs) const noexcept {
    return {
        .x = this->x + rhs.x,
        .y = this->y + rhs.y,
        .z = this->z + rhs.z,
    };
  }

  constexpr V3 operator-(const V3& rhs) const noexcept {
    return {
        .x = this->x - rhs.x,
        .y = this->y - rhs.y,
        .z = this->z - rhs.z,
    };
  }

  constexpr V3 operator+(const f32& rhs) const noexcept {
    return {
        .x = this->x + rhs,
        .y = this->y + rhs,
        .z = this->z + rhs,
    };
  }

  constexpr V3 operator-(const f32& rhs) const noexcept {
    return {
        .x = this->x - rhs,
        .y = this->y - rhs,
        .z = this->z - rhs,
    };
  }

  constexpr V3 operator*(const V3& rhs) const noexcept {
    return {
        .x = this->x + rhs.x,
        .y = this->y + rhs.y,
        .z = this->z + rhs.z,
    };
  }

  constexpr V3 operator*(const f32& rhs) const noexcept {
    return {
        .x = this->x * rhs,
        .y = this->y * rhs,
        .z = this->z * rhs,
    };
  }

  constexpr V3 operator/(const V3& rhs) const noexcept {
    return {
        .x = this->x / rhs.x,
        .y = this->y / rhs.y,
        .z = this->z / rhs.z,
    };
  }

  constexpr V3 operator/(const f32& rhs) const noexcept {
    return {
        .x = this->x / rhs,
        .y = this->y / rhs,
        .z = this->z / rhs,
    };
  }

  constexpr V3 operator-() const noexcept { return {.x = -this->x, .y = -this->y, .z = -this->z}; }

  constexpr f32 magnitude() const noexcept {
    const f32 xx = this->x * this->x;
    const f32 yy = this->y * this->y;
    const f32 zz = this->z * this->z;
    return xx + yy + zz;
  }

  constexpr V3 normalize() const noexcept {
    const f32 m = this->magnitude();
    const f32 mag = iseq(m, 0.f) ? 1.f : m;

    return {
        .x = this->x / mag,
        .y = this->y / mag,
        .z = this->z / mag,
    };
  }

  constexpr f32 dot(const V3& rhs) const noexcept {
    const f32 xx = this->x * rhs.x;
    const f32 yy = this->y * rhs.y;
    const f32 zz = this->z * rhs.z;
    return xx + yy + zz;
  }

  constexpr V3 cross(const V3& rhs) const noexcept {
    return {
        .x = (this->y * rhs.z) - (this->z * rhs.y),
        .y = (this->z * rhs.x) - (this->x * rhs.z),
        .z = (this->x * rhs.y) - (this->y * rhs.x),
    };
  }

  friend struct Color as_color(const V3& self) noexcept;
};

struct Vec {
  f32 x, y, z, w;

  static constexpr const i32 DIM_LEN = 4;

  template <i32 N>
  static constexpr Vec from(const nv::array::Array<f32, N>& arr) noexcept;

  /// @brief x squared
  constexpr f32 xx() const noexcept { return this->x * this->x; }

  /// @brief y squared
  constexpr f32 yy() const noexcept { return this->y * this->y; }

  /// @brief z squared
  constexpr f32 zz() const noexcept { return this->z * this->z; }

  /// @brief w squared
  constexpr f32 ww() const noexcept { return this->w * this->w; }

  constexpr f32 r() const noexcept { return this->x; }
  constexpr f32 red() const noexcept { return this->r(); }

  constexpr f32 g() const noexcept { return this->y; }
  constexpr f32 green() const noexcept { return this->g(); }

  constexpr f32 b() const noexcept { return this->z; }
  constexpr f32 blue() const noexcept { return this->b(); }

  constexpr f32 xa() const noexcept { return this->x; }
  constexpr f32 yb() const noexcept { return this->y; }
  constexpr f32 zc() const noexcept { return this->z; }
  constexpr f32 wd() const noexcept { return this->w; }

  static constexpr Vec color(f32 r, f32 g, f32 b) noexcept { return {.x = r, .y = g, .z = b, .w = 0.f}; }

  constexpr f32 dot(const Vec& rhs) const noexcept {
    const f32 xx = this->x * rhs.x;
    const f32 yy = this->y * rhs.y;
    const f32 zz = this->z * rhs.z;
    const f32 ww = this->w * rhs.w;
    return xx + yy + zz + ww;
  }

  constexpr Vec normalize() const noexcept {
    const f32 m = this->magnitude();
    const f32 mag = iseq(m, 0.f) ? 1.f : m;

    return {
        .x = std::sqrtf(this->x / mag),
        .y = std::sqrtf(this->y / mag),
        .z = std::sqrtf(this->z / mag),
        .w = std::sqrtf(this->w / mag),
    };
  }

  constexpr f32 magnitude() const noexcept {
    const f32 xx = this->x * this->x;
    const f32 yy = this->y * this->y;
    const f32 zz = this->z * this->z;
    const f32 ww = this->w * this->w;
    return xx + yy + zz + ww;
  }

  static constexpr Vec vector(f32 x, f32 y, f32 z) noexcept { return {.x = x, .y = y, .z = z, .w = 0.f}; }

  static constexpr Vec point(f32 x, f32 y, f32 z) noexcept { return {.x = x, .y = y, .z = z, .w = 1.f}; }

  constexpr bool is_vector() const noexcept { return iseq(this->w, 0.f); }

  constexpr bool is_point() const noexcept { return iseq(this->w, 1.f); }

  constexpr V3 as_v3() const noexcept { return {.x = this->x, .y = this->y, .z = this->z}; }

  constexpr Vec operator-() const noexcept { return {.x = -this->x, .y = -this->y, .z = -this->z, .w = this->w}; }

  constexpr bool operator==(const Vec& rhs) const noexcept {
    if (this == &rhs) {
      return true;
    }
    return iseq(this->x, rhs.x) && iseq(this->y, rhs.y) && iseq(this->z, rhs.z) && iseq(this->w, rhs.w);
  }

  constexpr bool operator!=(const Vec& rhs) const noexcept { return !(*this == rhs); }

  constexpr Vec operator+(const Vec& rhs) const noexcept {
    return {
        .x = this->x + rhs.x,
        .y = this->y + rhs.y,
        .z = this->z + rhs.z,
        .w = (this->w + rhs.w) >= 1.f ? 1.f : 0.f,
    };
  }

  constexpr Vec operator-(const Vec& rhs) const noexcept {
    return {
        .x = this->x - rhs.x,
        .y = this->y - rhs.y,
        .z = this->z - rhs.z,
        .w = (this->w + rhs.w) >= 1.f ? 1.f : 0.f,
    };
  }

  constexpr Vec operator+(const f32& rhs) const noexcept {
    return {
        .x = this->x + rhs,
        .y = this->y + rhs,
        .z = this->z + rhs,
        .w = iseq(this->w, 1.f) ? 1.f : 0.f,
    };
  }

  constexpr Vec operator-(const f32& rhs) const noexcept {
    return {
        .x = this->x - rhs,
        .y = this->y - rhs,
        .z = this->z - rhs,
        .w = iseq(this->w, 1.f) ? 1.f : 0.f,
    };
  }

  constexpr Vec operator*(const Vec& rhs) const noexcept {
    return {
        .x = this->x + rhs.x,
        .y = this->y + rhs.y,
        .z = this->z + rhs.z,
        .w = (this->w + rhs.w) >= 1.f ? 1.f : 0.f,
    };
  }

  constexpr Vec operator*(const f32& rhs) const noexcept {
    return {
        .x = this->x * rhs,
        .y = this->y * rhs,
        .z = this->z * rhs,
        .w = iseq(this->w, 1.f) ? 1.f : 0.f,
    };
  }

  constexpr Vec operator/(const Vec& rhs) const noexcept {
    return {
        .x = this->x / rhs.x,
        .y = this->y / rhs.y,
        .z = this->z / rhs.z,
        .w = (this->w + rhs.w) >= 1.f ? 1.f : 0.f,
    };
  }

  constexpr Vec operator/(const f32& rhs) const noexcept {
    return {
        .x = this->x / rhs,
        .y = this->y / rhs,
        .z = this->z / rhs,
        .w = iseq(this->w, 1.f) ? 1.f : 0.f,
    };
  }
};

inline constexpr Vec make_vector(f32 x, f32 y, f32 z) noexcept { return Vec::vector(x, y, z); }

inline constexpr Vec make_point(f32 x, f32 y, f32 z) noexcept { return Vec::point(x, y, z); }

/// @brief byte representation of a [V3]
/// @details in the range (0 - 255)
struct Color {
  u8 r, g, b;

  /// @brief f32 range (0.0f - 1.0f) conversion to byte range (0 - 255)
  /// @details for byte to f32 conversion, @see [v3]
  static constexpr Color from(f32 r, f32 g, f32 b) noexcept {
    // NOTE: algo for conversion from 0 - 255 taken from:
    // http://eastfarthing.com/blog/2015-12-19-color/
    const i32 red = static_cast<i32>(std::clamp(r * 256.f, 0.f, 255.f));
    const i32 green = static_cast<i32>(std::clamp(g * 256.f, 0.f, 255.f));
    const i32 blue = static_cast<i32>(std::clamp(b * 256.f, 0.f, 255.f));

    return {
        .r = static_cast<u8>(red),
        .g = static_cast<u8>(green),
        .b = static_cast<u8>(blue),
    };
  }

  static constexpr Color from(const V3& v) noexcept { return Color::from(v.r(), v.g(), v.b()); }

  constexpr u8 red() const noexcept { return this->r; }
  constexpr u8 blue() const noexcept { return this->b; }
  constexpr u8 green() const noexcept { return this->g; }

  constexpr V3 as_v3() const noexcept { return V3::from_color(this->r, this->g, this->b); }
};

constexpr V3 v3(f32 x, f32 y, f32 z) noexcept { return {.x = x, .y = y, .z = z}; }

/// @brief byte range (0 - 255) conversion to f32 range (0.0f - 1.0f)
/// @details for f32 to byte conversion, @see [color]
constexpr V3 v3(u8 r, u8 g, u8 b) noexcept { return V3::from_color(r, g, b); }

constexpr V3 v3(const Color& color) noexcept { return v3(color.r, color.g, color.b); }

/// @brief f32 range (0.0f - 1.0f) conversion to byte range (0 - 255)
/// @details for byte to f32 conversion, @see [v3]
constexpr Color color(f32 r, f32 g, f32 b) noexcept { return Color::from(r, g, b); }

constexpr Color color(const V3 v) noexcept { return color(v.r(), v.g(), v.b()); }

namespace ct {

consteval V3 v3(f32 x, f32 y, f32 z) noexcept { return {.x = x, .y = y, .z = z}; }
consteval V3 v3(const Color& color) noexcept { return color.as_v3(); }

}  // namespace ct

template <>
constexpr Vec Vec::from(const nv::array::Array<f32, 4>& arr) noexcept {
  return {
      .x = arr[0],
      .y = arr[1],
      .z = arr[2],
      .w = arr[3],
  };
}

template <>
constexpr Vec Vec::from(const nv::array::Array<f32, 3>& arr) noexcept {
  return {
      .x = arr[0],
      .y = arr[1],
      .z = arr[2],
      .w = 1.f,
  };
}

template <>
constexpr Vec Vec::from(const nv::array::Array<f32, 2>& arr) noexcept {
  return {
      .x = arr[0],
      .y = arr[1],
      .z = 0.f,
      .w = 1.f,
  };
}

}  // namespace rad
