project(
  'raydium',
  'cpp',
  meson_version: '>= 1.3.0',
  version: files('.version'),
  default_options: [
    # 'c_std=c23,c2y,c2x,gnu2x,gnu23,gnu2y',
    # 'cpp_std=c++2a,c++20c++23,c++26,gnu++2a,gnu++20,gnu++23,gnu++26',
    'cpp_std=c++latest,c++23,c++26,gnu++23,gnu++26',
    'cpp_eh=none',
    'cpp_rtti=false',
    'werror=true',
    'b_ndebug=if-release',
    'default_library=static',
    'warning_level=3',
  ],
)

# For some reason, we need to define LOAD_PNM so that SDL3_image can load pnm files... what the actual fuck
# is going on with SDL3_image meson wrapdb holy shitballs my guy. I just spent LITERALLY 10 FUCKING HOURS TRYING TO FIGURE THIS SHIT OUT
# I LOVE YOU SDL3 DEVS BUT GET YO SHIT TOGETHER WTF!?!?!?!?!?!?!?!?!?!?
add_global_arguments('-DLOAD_PNM=1', language: 'c')

add_global_arguments('-Wno-static-in-inline', language: 'c')
add_global_arguments('-Wno-gnu-statement-expression', language: 'c')

# '-Doptional_CONFIG_SELECT_OPTIONAL=optional_OPTIONAL_NONSTD',
# '-Doptional_CONFIG_NO_EXCEPTIONS=1',
# '-Dnsel_CONFIG_SELECT_EXPECTED=nsel_EXPECTED_NONSTD',
# '-Dnsel_CONFIG_NO_EXCEPTIONS=1',
# '-Dspan_CONFIG_NO_EXCEPTIONS=1',
# '-Dspan_FEATURE_NON_MEMBER_FIRST_LAST_SUB=1',
# '-Dspan_FEATURE_MAKE_SPAN=1',
# '-Dnssv_CONFIG_SELECT_STRING_VIEW=nssv_STRING_VIEW_NONSTD',
# '-Dnssv_CONFIG_NO_EXCEPTIONS=1',
# '-Dnssv_CONFIG_STD_SV_OPERATOR=1',
# '-Dvariant_CONFIG_SELECT_VARIANT=variant_VARIANT_NONSTD',
# '-Dvariant_CONFIG_NO_EXCEPTIONS=1',

args = ['-DLOAD_PNM=1']

hedley_dep = dependency('hedley')
nv_dep = dependency('libnv')
werror_off = [

  'warning_level=0',
  'werror=false',
  'default_library=shared',
]

sdl3_dep = dependency(
  'sdl3',
  default_options: werror_off,
  required: true,
)

# NOTE: For some dumbass reason, the wrapdb version of SDL3_image does not include a source file (IMG.c): https://github.com/mesonbuild/wrapdb/issues/2246
# so if you encounter a 'undefined reference to symbol IMG_Load', edit the meson.bulid in subprojects/SDL3_image<version>/src/meson.build and add 'IMG.c' into the list of files
# seriously though what the actual fuck man... lmao this is dogshit

sdl3_image_dep = dependency(
  'sdl3_image',
  default_options: werror_off,
  required: true,
)

dependencies = [
  hedley_dep,
  nv_dep,
  sdl3_dep,
  sdl3_image_dep,
]

inc = include_directories(
  'include',
  'include/lib',
)

# Project Modules
common_lib = static_library(
  'lib',
  files(
    'src/common.cpp',
    'src/render.cpp',
  ),
  include_directories: inc,
  dependencies: dependencies,
  install: true,
  cpp_pch: 'pch/raydium_pch.h',
  cpp_args: args,
)

common_dep = declare_dependency(
  include_directories: inc,
  link_with: common_lib,
)

dependencies += common_dep

# Project Executables (if any)

executable(
  'raydium',
  'src/main.cpp',
  include_directories: inc,
  cpp_pch: 'pch/raydium_pch.h',
  dependencies: dependencies,
  install: true,

  cpp_args: args,
)

# Tests
subdir('tests')
