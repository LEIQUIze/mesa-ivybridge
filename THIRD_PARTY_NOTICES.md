# Third-party software

## Mesa

The patches in `patches/` change files of [Mesa](https://www.mesa3d.org/) 26.3.2 and contain pieces of them. All 50 files are under the MIT licence; we checked each one. Their notices name:

- Copyright 2006 to 2024 Intel Corporation
- Copyright 2007 and 2008 VMware, Inc.

and Mesa's history names many more people. The text of the licence is in [LICENSES/MIT.txt](LICENSES/MIT.txt). The package you build contains the compiled Mesa, parts of which are under other licences (Apache-2.0, BSD-3-Clause, BSL-1.0 and SGI-B-2.0;
and one header of the Linux kernel, `dma-buf.h`, is under GPL-2.0 with the exception that lets any program use it to call the kernel); it installs their texts, and the notices of every file that was compiled, in `/usr/share/licenses`.

Mesa's source is not in this repository: the build downloads it from `archive.mesa3d.org` and checks its SHA-256.

## Used to build, run or test

| Component | Used for | Licence |
|---|---|---|
| [libdrm](https://gitlab.freedesktop.org/mesa/drm), [libglvnd](https://gitlab.freedesktop.org/glvnd/libglvnd), Wayland, X11, zlib, zstd, expat, libelf, libudev | the drivers link to them | MIT, BSD-3-Clause, Zlib, LGPL-3.0-or-later or GPL-2.0-or-later (libelf), LGPL-2.1-or-later (libudev) |
| [Meson](https://mesonbuild.com/), LLVM, Clang, libclc, [SPIRV-LLVM-Translator](https://github.com/KhronosGroup/SPIRV-LLVM-Translator) | building only | Apache-2.0, with the LLVM exception where it applies; NCSA |
| [VK-GL-CTS](https://github.com/KhronosGroup/VK-GL-CTS) | testing | Apache-2.0 |

None of it is included here.

## Names

OpenGL and Vulkan are trademarks used by Khronos Group, Intel and Ivy Bridge belong to Intel, Direct3D to Microsoft, Blender to the Blender Foundation; other names belong to their owners. They are used here only to say what the software works
with. The driver is not certified by Khronos, and nobody named in this repository has endorsed or reviewed it.
