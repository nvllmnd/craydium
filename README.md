# cxx-meson-template

Nvllmnd's C/C++ Meson Build Project Template

## Note on SDL3_Image usage

For some obsurd reason, the version of SDL3_image in meson wrapdb does not
include a source file (IMG.c) so if you encounter a
'undefined reference to symbol IMG_Load', edit the meson.build file in
subprojects/SDL3_image[version]/src/meson.build and add 'IMG.c'
into the list of files

[for details on all this](https://github.com/mesonbuild/wrapdb/issues/2246)

Also of note (but not requiring any action from developer),
meson wrapdb version SDL3_image does not have LOAD_PNM defined
(and who knows what else) defined, so its added in this projects root
meson.build file. However, If you run into any other issues where SDL3_image
is rejecting a file format that is expected to be supported, find the relevant
