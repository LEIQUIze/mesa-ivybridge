# Testing

## The conformance tests

[VK-GL-CTS](https://github.com/KhronosGroup/VK-GL-CTS) from Khronos is the main test. Build it by its own instructions and point it at the driver you want to test (see [BUILDING.md](BUILDING.md)). For example:

```sh
./deqp-vk --deqp-case='dEQP-VK.synchronization.basic.*'
EGL_PLATFORM=surfaceless ./glcts --deqp-case='KHR-GL46.texture_gather.*'
```

Vulkan alone has 3.2 million cases, too many for this chip. What we learnt about choosing:

- One case in every N skips whole small groups. Take at least one from **every group**, then one from every pair of test and image format.
- After changing the compiler, set `MESA_SHADER_CACHE_DISABLE=1`. Old shaders from the cache once made 471 cases pass that were broken.
- Compare every failure with the official driver before calling it a regression.
- A case that passes one hour and fails the next, without a change in the code, usually means that some state is not being set.

## Risks

**A wrong command can hang the graphics chip**, and sometimes the computer. Save your work first. Known to hang, with the official driver too: `*.8_samples.*` combined with stencil and a fragment shader that writes
depth.

Old laptops overheat in long runs. Run them with a cooler, in parts, and stop when the temperature nears the limit of the machine.

To look at the commands of a test that would hang, without sending them: `INTEL_NO_HW=1 INTEL_DEBUG=bat ./deqp-vk ...` (patch 0037).

## Probes

`tests/probes` has small programs for questions that the conformance tests do not answer. The first lines of each say how to compile it; they need the headers of EGL, OpenGL, Vulkan or libdrm.

| Program | Question | Official driver | Patched |
|---|---|---|---|
| `event-wait.c` | does the chip wait for an event signalled after submission? | no, it copies old data | yes |
| `border-colour.c` | which border colours can integer textures give? | few | few (limit of the chip) |
| `pin.c` | does the kernel honour fixed addresses in graphics memory, also with two processes? | the driver is not involved | |

We used about twenty more, for buffer addresses, image reads in every stage, 10-bit vertices, null descriptors, scratch memory, sampler heaps and Direct3D 9 to 12. They will be added as they are cleaned up.

## The check at boot

`ivb-driver test` draws and reads back in OpenGL, OpenGL ES, GBM and Vulkan in under a second. The package runs it at every boot and falls back to the official driver if it fails.

## Continuous integration

CI checks that the series applies to the official source, and builds the whole package in an Arch Linux container when the patches or the recipe change. It then installs both packages next to the official Mesa, switches there and back, checks that every
library finds what it needs, and removes them (`packaging/arch/test-package.sh`). It has no Ivy Bridge, so **it does
not test the driver**. Changes to the patches need test results from a real chip.

## The files that GitHub builds

On 25 December 2026 we took the two packages that GitHub had built, unpacked them on the i3-3227U without installing them on it, and:

- compared them with the package that this computer had built for itself, and used since 24 December: the graphics libraries (EGL, GLX, GBM, Gallium and Vulkan, in 64 and 32 bits,
  and the copy for Flatpak: 18 files) are identical, byte for byte. The OpenCL shim differs only in its build identifier. The tools and the two test programs differ, because they were rewritten;
- installed them in a new Arch Linux system (the official bootstrap image, in a container that sees the real HD 4000), next to the official Mesa 26.3.3: first the 64-bit package alone, then both.
  The drawing test passed in 64 and 32 bits (OpenGL, OpenGL ES, GBM and Vulkan), and the patched driver became that system's. Going back, switching again and removing both in use also worked;
  nothing was left behind, and the official Mesa stayed whole.

Not done with these packages: booting a computer with them. A container does not boot, so the test before the login screen and the recovery from a black screen were not part of this. The build repeats exactly only with the same compiler, so a later build may differ.
To compare one of yours: `bsdtar -xf PACKAGE -C FOLDER`, then `cmp` on the files under `usr/lib/mesa-ivybridge`.
