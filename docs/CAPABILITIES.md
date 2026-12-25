# What the driver offers, and how well

"Official" is Mesa 26.3.2 as Arch Linux ships it. "Patched" is the same version with this series. Everything was measured on one HD Graphics 4000.

How each thing is done: **native** by the chip, or by the **driver** (extra shader code, internal compute shaders, or work on the processor).

## Features

| | Official | Patched | How |
|---|---|---|---|
| OpenGL | 4.2 | 4.6 | driver |
| OpenGL ES | 3.0 | 3.2 | driver |
| Vulkan | 1.2 | 1.3 | driver |
| `bufferDeviceAddress` | no | yes, 1,008 MB in all | driver |
| copying query results in Vulkan (mandatory since 1.0) | empty function | yes | driver |
| `vkCmdWaitEvents`, event signalled after submission (mandatory since 1.0) | did not wait | waits | driver |
| indirect draws with multiview (mandatory since 1.1) | wrong | right | driver |
| storage image reads outside fragment and compute shaders (mandatory since 1.0) | garbage | right | native, another unit |
| 24-bit and 48-bit vertex formats in Vulkan | announced, broken | right | native |
| 10-bit vertex formats (packed normals) | no | yes | driver |
| null descriptors (`VK_EXT_robustness2`) | wrote to address 0 | safe | driver |
| 64-bit integers in Vulkan shaders | no | yes | driver |
| 8-bit and 16-bit integers in Vulkan | no | yes | driver |
| push constants | 128 bytes | 256 bytes | driver |
| HiZ in Vulkan | no | yes, 1 to 8 samples | native |
| layered views of multisampled images | wrong | right | driver |
| drawing to the planes of a video image | wrong plane | right | driver |
| integer cube maps | wrong at the edges | right | native |
| empty dispatch, mismatched image format, image read without format | **hung the chip** | harmless | driver |
| the sampler heap of DXVK 3 | no | yes, for DXVK only | driver |
| OpenCL, through Mesa's Rusticl and Zink over this driver | crashed | 3.0 | driver |

## Conformance tests

These are the public tests of Khronos (VK-GL-CTS), run by us on 24 December 2026. **Running them is not certification**: that is a formal process of Khronos, and
nobody has gone through it here.

| Set | Pass | Fail | Skipped | Official driver |
|---|---:|---:|---:|---|
| OpenGL 4.6, complete (19,714 cases) | 15,332 | 6 | 4,376 | cannot run it: offers 4.2 |
| OpenGL 4.2, regression | 1,363 | 0 | 175 | |
| OpenGL ES 3.2 (KHR, complete) | 1,392 | 6 | 7 | cannot run it: offers 3.0 |
| OpenGL ES 3.1, one case in four | 9,376 | 0 | 75 | cannot run it |
| OpenGL ES 3.0 and 2.0, regression | 6,162 | 0 | 32 | |
| Vulkan, mandatory features and limits up to 1.3 | 47 | 0 | 16 | announces 1.2 only |
| Vulkan, two samples that cover every group | 9,015 | 2 | 14,129 | fails the cases listed in PATCHES.md |
| Vulkan, sample by format | 6,015 | 9 | 13,114 | |
| Vulkan, null index buffer, whole family | 224 | 0 | 0 | fails |
| Vulkan, small integers, push constants and `load_store_op_none`, random sample | 1,076 | 0 | 2,000 | mostly skipped |

"Pass" includes 12 quality warnings, which the rules accept. "Skipped" are cases that the test considers optional for the driver. These runs used the first 43 patches;
the 44th only announces an extension. The packaged build then repeated five of the lists (10,138 pass, 7 fail, the same 7 cases).

**Vulkan was not run in full**: it has 3.2 million cases. What is outside the samples is unknown. The lists of cases in the samples are not published yet, so these totals cannot be repeated
exactly; the complete sets can.

### Known failures

| Cases | Cause |
|---|---|
| 12: border colour of integer textures (6 in OpenGL 4.6 and the same 6 in ES 3.2) | the chip converts the colour by a rule that cannot give the requested value |
| 9: logic operations on integer colours, Vulkan | the chip does them on normalised formats only. They are ignored, because forcing them hangs the chip; same failure in the official driver |
| 1: precision in a mipmapped cube | 34 pixels beyond the tolerance, same in the official driver |
| 1: conformance version | the driver does not declare itself certified, and it is not |

Also wrong, outside the samples: integer borders of value 1, and `textureGather` with comparison and mirrored repeat in Vulkan.

**Hangs the chip**, with the official driver too: 8 samples, stencil enabled and a fragment shader that writes depth. The case was left out on purpose.

**Unstable once:** `texture_gather.plain-gather-uint-cube-array` (OpenGL) read zeros in one run, and passed the next 125 repetitions. The cause is unknown.

## Programs

| Program | Official | Patched |
|---|---|---|
| Blender 5.3.1, OpenGL | no graphics context | renders with EEVEE |
| Blender 5.3.1, Vulkan | refuses | renders; 99.997 % of the pixels equal those of OpenGL |
| DXVK 2.6.2, 2.7.1 and 3.2.1, 64 and 32 bits | refuse the driver | our 6 groups of checks for Direct3D 11 and 19 for Direct3D 9 pass in each |
| Direct3D 12 in Wine 11.23 (feature level 11.0) | works, with a wrong occlusion query | our checks pass |
| VKD3D-Proton | no | **no** |
| `ffmpeg`, Vulkan filters rotate, flip, blur, average, noise | blur and rotate hang the chip | right; rotate and flip identical to the software result |
| `ffmpeg` with `libplacebo` | 3.7 dB against the software result | 36.9 dB |
| `ffmpeg`, 6 OpenCL filters | crash | rotate identical to software, the others 42 to 64 dB |
| GTK 4 in Vulkan | right | right |
| Flatpak programs | the runtime's own driver | the patched driver loads by itself |
| commercial games | not tested | **not tested** |
