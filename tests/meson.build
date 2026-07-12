unity_dep = dependency('unity')

dependencies += unity_dep

strings_test = executable(
  'tests_strings',
  files('../tests/strings.c'),
  include_directories: inc,
  c_pch: '../pch/project_pch.h',
  dependencies: dependencies,
  install: true,
)

test('strings', strings_test)


