#include "lib/render.h"

#include <SDL3/SDL_log.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "lib/common.h"
#include "nv/core/algo.h"
#include "nv/core/spad.h"
#include "nv/cxx/opt.hpp"

rad::Canvas rad::Canvas::make(const i32 width, const i32 height) noexcept {
  const i32 w = width < 0 ? 0 : width;
  const i32 h = height < 0 ? 0 : height;

  V3* surface = new V3[w * h]();

  if (nullptr == surface) [[unlikely]] {
    return {};
  }

  return {.width = width, .height = height, .surface = surface};
}

void rad::Canvas::destroy(rad::Canvas* self) noexcept {
  if (self && self->surface) {
    delete[] self->surface;

    memset(self, 0, sizeof(rad::Canvas));
  }
}

bool rad::Canvas::put(i32 x, i32 y, V3 color) noexcept {
  if (auto opt = index2d(this->mut_slice(), this->width, x, y); opt.is_some()) {
    V3* ptr = opt.unwrap();
    *ptr = color;
    return true;
  }
  return false;
}

void rad::Canvas::save_as_ppm(const char* filepath) noexcept {
  // const HeaderBytes header = header_bytes(make_header(this->width, this->height));
  // const usize header_len = header.len;

  if (FILE* f = std::fopen(filepath, "w+")) [[likely]] {
    const usize size = this->len();

    StringPad* pad = scratchpad();
    spad_build_start(pad);

    spad_fappend(pad, "P3\n%d %d\n255\n", this->width, this->height);

    isize line_len = 0;

    for (i32 i = 0; i < static_cast<i32>(size); i++) {
      const V3& p = this->surface[i];

      const Color c = Color::from(p);

      const byte bytes[3] = {c.r, c.g, c.b};

      for (i32 j = 0; j < 3; j++) {
        const isize format_len = fstring_length("%d ", bytes[j]);

        spad_fappend(pad, "%d ", bytes[j]);

        line_len += format_len;

        if ((line_len + sizeof("255") - 1) >= 70) {
          spad_append(pad, "\n");
          line_len = 0;
        }
      }
    }

    std::fwrite(pad->begin, 1, spad_length(pad), f);

    // free(buf);

    std::fwrite("\n\n", 1, sizeof("\n\n"), f);

    std::fclose(f);
  }
}

// void Canvas::save_as_ppm(std::string_view filepath) noexcept {}
