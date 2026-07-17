#pragma once

#include <cmath>
#include <optional>

#include "matrix.hpp"

namespace rad::tform {

struct Transform {
  rad::mat::Mat4 matrix;

  static constexpr Transform identity() noexcept { return {.matrix = rad::mat::identity4()}; }

  static constexpr Transform translation(f32 x, f32 y, f32 z) noexcept {
    return {
        .matrix = {1.f, 0.f, 0.f, x, 0.f, 1.f, 0.f, y, 0.f, 0.f, 1.f, z, 0.f, 0.f, 0.f, 1.f},
    };
  }

  static constexpr Transform translation(const V3& vec) noexcept { return Transform::translation(vec.x, vec.y, vec.z); }
  static constexpr Transform translation(const Vec& vec) noexcept {
    return Transform::translation(vec.x, vec.y, vec.z);
  }

  static constexpr Transform scaling(f32 x, f32 y, f32 z) noexcept {
    return {
        .matrix = {x, 0.f, 0.f, 0.f, 0.f, y, 0.f, 0.f, 0.f, 0.f, z, 0.f, 0.f, 0.f, 0.f, 1.f},
    };
  }

  static constexpr Transform scaling(const V3& vec) noexcept { return Transform::translation(vec.x, vec.y, vec.z); }
  static constexpr Transform scaling(const Vec& vec) noexcept { return Transform::translation(vec.x, vec.y, vec.z); }

  static constexpr Transform rotation_x(f32 rads) noexcept {
    return {
        .matrix = {1.f, 0.f, 0.f, 0.f, 0.f, std::cosf(rads), -std::sinf(rads), 0.f, 0.f, std::sinf(rads),
                   std::cosf(rads), 0.f, 0.f, 0.f, 0.f, 1.f},
    };
  }

  static constexpr Transform rotation_y(f32 rads) noexcept {
    return {.matrix = {std::cosf(rads), 0.f, std::sinf(rads), 0.f, 0.f, 1.f, 0.f, 0.f, -std::sinf(rads), 0.f,
                       std::cosf(rads), 0.f, 0.f, 0.f, 0.f, 1.f}};
  }
  static constexpr Transform rotation_z(f32 rads) noexcept {
    return {.matrix = {std::cosf(rads), -std::sinf(rads), 0.f, 0.f, std::sinf(rads), std::cosf(rads), 0.f, 0.f, 0.f,
                       0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f}};
  }

  static constexpr Transform shearing(f32 xy, f32 xz, f32 yx, f32 yz, f32 zx, f32 zy) noexcept {
    return {.matrix = {1.f, xy, xz, 0.f, yx, 1.f, yz, 0.f, zx, zy, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f}};
  }

  constexpr Transform operator*(const Transform& rhs) const noexcept { return {.matrix = this->matrix * rhs.matrix}; }
};

struct TransformBuilder {
  rad::mat::Mat4 matrix;

  static constexpr Transform identity() noexcept { return {.matrix = rad::mat::identity4()}; }

  constexpr decltype(auto) translation(this TransformBuilder&& self, f32 x, f32 y, f32 z) noexcept {
    self.matrix *= Transform::translation(x, y, z);
    return self;
  }

  constexpr decltype(auto) translation(this TransformBuilder&& self, const V3& vec) noexcept {
    return std::forward<TransformBuilder>(self).translation(vec.x, vec.y, vec.z);
  }

  constexpr decltype(auto) translation(this TransformBuilder&& self, const Vec& vec) noexcept {
    return std::forward<TransformBuilder>(self).translation(vec.x, vec.y, vec.z);
  }

  constexpr decltype(auto) scaling(this TransformBuilder&& self, f32 x, f32 y, f32 z) noexcept {
    self.matrix *= Transform::scaling(x, y, z);
    return self;
  }

  constexpr decltype(auto) scaling(this TransformBuilder&& self, const V3& vec) noexcept {
    return std::forward<TransformBuilder>(self).scaling(vec.x, vec.y, vec.z);
  }

  constexpr decltype(auto) scaling(this TransformBuilder&& self, const Vec& vec) noexcept {
    return std::forward<TransformBuilder>(self).scaling(vec.x, vec.y, vec.z);
  }

  constexpr decltype(auto) rotation_x(this TransformBuilder&& self, f32 rads) noexcept {
    self.matrix *= Transform::rotation_x(rads);
    return self;
  }

  constexpr decltype(auto) rotation_y(this TransformBuilder&& self, f32 rads) noexcept {
    self.matrix *= Transform::rotation_x(rads);
    return self;
  }
  constexpr decltype(auto) rotation_z(this TransformBuilder&& self, f32 rads) noexcept {
    self.matrix *= Transform::rotation_x(rads);
    return self;
  }

  constexpr decltype(auto) shearing(this TransformBuilder&& self, f32 xy, f32 xz, f32 yx, f32 yz, f32 zx,
                                    f32 zy) noexcept {
    self.matrix *= Transform::shearing(xy, xz, yx, yz, zx, zy);
    return self;
  }

  constexpr Transform build(this TransformBuilder&& self) noexcept { return self.matrix; }
};

}  // namespace rad::tform
