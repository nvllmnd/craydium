#include "lib/common.h"

#include <sys/mman.h>

#include "nv/core/constants.h"
#include "nv/core/log.h"
#include "nv/core/spad.h"

static char* PAD_MEM_BEGIN = nullptr;
static char* PAD_MEM_END = nullptr;
static StringPad PAD = {};

static constexpr const usize PAD_SIZE = MEGABYTES(16);

#if __cplusplus
#endif

#if defined(__cpp_lib_print)
#endif

StringPad* rad::scratchpad() noexcept {
  if (!PAD_MEM_BEGIN || !PAD_MEM_END) [[unlikely]] {
    void* begin = mmap(nullptr, PAD_SIZE, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    if (begin == MAP_FAILED) [[unlikely]] {
      LOG_FATAL("Failed to mmap block of size: %lu for ScratchPad/StringPad!", PAD_SIZE);
    }
    char* end = static_cast<char*>(begin) + PAD_SIZE;

    PAD_MEM_BEGIN = static_cast<char*>(begin);
    PAD_MEM_END = end;

    PAD = spad_new(PAD_MEM_BEGIN, PAD_MEM_END);
  }

  return &PAD;
}
