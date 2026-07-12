project(
  # TODO: Enter Name Here
  '',
  # TODO: Change c/c++ here
  'c',
  meson_version : '>= 1.3.0',
  version : files('.version'),
  default_options : [
    # TODO: C/C++ Versions here
    'c_std=c23,c2y,c2x,gnu2x,gnu23,gnu2y',
    'werror=true',
    'b_ndebug=if-release',
    'default_library=static',
    'warning_level=3'
  ],
)

add_global_arguments('-Wno-static-in-inline', language: 'c')
add_global_arguments('-Wno-gnu-statement-expression', language: 'c')


# TODO: Meson subprojects and wrap dependencies
hedley_dep = dependency('hedley')
nv_dep = dependency('libnv')


dependencies = [
  hedley_dep,
  nv_dep,
]

inc = include_directories(
  'include',
)

# Project Modules
lib = static_library(
  'lib',
  files(
    'src/lib.c',
  ),
  include_directories: inc,
  dependencies: dependencies,
  install: true,
  c_pch: 'pch/project_pch.h',
)

lib_dep = declare_dependency(
  include_directories: inc,
  link_with: lib,
)

dependencies += lib_dep


# Project Executables (if any)

exe = executable(
  'out',
  'src/main.c',
  include_directories: inc,
  c_pch: 'pch/project_pch.h',
  dependencies : dependencies,
  install : true,
)


# Tests
subdir('tests')



