# The patches

44 patches on top of the official `mesa-26.3.2.tar.xz`, in the order of `patches/series`. They change 50 files: 3,418 lines added, 286 removed.

| Component | What it is | Lines added |
|---|---|---:|
| `src/intel/vulkan_hasvk` | Vulkan driver for generations 7 and 8 | 2,040 |
| `src/gallium/drivers/crocus` | OpenGL driver for generations 4 to 8 | 814 |
| `src/intel/compiler/elk` | shader compiler for generations 4 to 8 | 505 |
| `src/intel/isl`, `src/intel/blorp` | formats, surfaces and copies | 49 |
| `src/compiler/nir`, `src/mesa/state_tracker` | shared parts of Mesa | 10 |

The commits carry only a number. Mesa asks that AI models write neither code comments nor commit messages for it, so the explanation lives here and not in
the source. See [UPSTREAM.md](UPSTREAM.md).

The last column says what kind of limit was there:

- **defect**: the driver did it wrong;
- **missing**: nobody had written it for this chip;
- **artificial**: the chip could do it, and the driver did not say so;
- **hardware**: the chip cannot do it, and the driver now gets the same result another way.

## OpenGL (crocus and the compiler)

| Patch | What changes | Why Ivy Bridge was without it | Limit |
|---|---|---|---|
| 0001 | the `textureGather` workaround for integer RG32 writes to the right texture | it used the channel number as the texture number, and spoiled the swizzles of textures 0 to 3 | defect |
| 0002 | the availability of a query is read at its own position in the buffer | the offset was forgotten; Haswell has the same code | defect |
| 0003 | query results written to a buffer (GL 4.4) | the command processor cannot do arithmetic (`MI_MATH`); the processor does it, and the value is written in order | hardware |
| 0004 | reading stencil as a texture (GL 4.3, ES 3.1) | the sampler cannot read the W tiling; the copy to a readable format existed, and a format check kept Ivy Bridge out | artificial |
| 0005 | announces robust access, query buffers and GLSL 4.60 | robust access had been enabled for the neighbouring chips only. There was an unwritten reason: block reads of a uniform buffer check the limit 16 times too loosely. Patch 0021 fixes that, and only with it is the announcement right | artificial, over a real limit |
| 0006 | immediate writes, conditional draws and dispatches, clip distances | function pointers filled in for Haswell only; clipping used the vertex shader's mask even with geometry or tessellation; overflow compared the wrong fields | missing, defect |
| 0007 | `GL_MAX_INTEGER_SAMPLES` never below 1 | it became 0, below the specification's minimum | defect |
| 0009 | a condition also applies to direct compute dispatches | it applied to indirect ones only | defect |
| 0011 | rendering to multisampled signed-integer images; transform feedback offsets; primitive restart with any index | the chip has no multisampled SINT: it is written as UINT and the shader adjusts the value. It restarts only on "all bits set", so indices are converted | hardware, and one defect |
| 0012 | double-precision add with rounding, and rectangle textures in vertex shaders | two cases missing in the vector code generator | missing |
| 0013 | small depth levels use HiZ only when their size is a multiple of 8x4 | the rule existed for Haswell; small levels read wrong depths | defect |
| 0014 | `textureGather` with comparison and mirrored repeat; `textureGather` of integer cubes | two silicon defects: the comparison moves to the shader; the integer is read as normalised and converted back exactly | hardware |
| 0015 | local arrays with a variable index live in scratch memory; forced loop unrolling has a cost ceiling; a shader too large for 16-bit jumps fails with a message; scratch size is always enough | the compiler unrolled every loop that touched an array: one Blender 5.3 shader passed 32,000 instructions and the jump overflowed | hardware, defect |
| 0016 | triangle strips with a geometry shader become lists, in the specified order | the chip delivers odd triangles with their vertices in another order | hardware |
| 0017 | default tessellation levels aligned; an empty write to `gl_TessLevelInner` is dropped | without a control shader, meshes came out with swapped levels; Haswell too | defect |
| 0021 | exact limits for uniform buffers; a null image points to a page of its own | see [Memory protection](#memory-protection) | defect |
| 0025 | no HiZ for layered images whose height is not a multiple of 4 | the driver rounds the height for HiZ operations, and on this chip the distance between layers follows the height, so they wrote to the wrong place | defect |
| 0026 | multisampled texture views that start after the first layer | the manual requires first layer zero; the layer is now added in the shader | hardware |
| 0029 | a missing or incomplete image reads zero even after a write | a regression of patch 0021, found in the last test round | our defect |

## Vulkan (hasvk and the compiler)

| Patch | What changes | Why Ivy Bridge was without it | Limit |
|---|---|---|---|
| 0008 | `bufferDeviceAddress`, the only mandatory feature missing for Vulkan 1.3 | the chip has no 64-bit addressing messages; see [HARDWARE.md](HARDWARE.md) | hardware |
| 0010 | a barrier flushes the render cache after image writes | only on Ivy Bridge do typed writes go through that cache; the OpenGL driver knew it | defect |
| 0018 | `shaderInt64` | the compiler already split 64-bit integers for this chip | artificial |
| 0019 | `vkCmdCopyQueryPoolResults`, mandatory since Vulkan 1.0 | the function was empty for lack of arithmetic in the command processor; an internal compute shader does it | hardware |
| 0020 | `textureGather` follows the image's swizzle | the driver gave up; the channel is now chosen in the shader | missing |
| 0021 | exact limits for uniform buffers; safe null descriptors | see [Memory protection](#memory-protection) | defect |
| 0022 | 24-bit and 48-bit vertex formats | announced, but rejected by a filter meant for images | defect |
| 0023 | `B5G6R5` and `A1B5G5R5` are no longer announced as render targets | the chip swaps channels only when reading, so red and blue came out swapped. They are optional | defect |
| 0024 | textures without a swizzle do not pay for one; uniform buffers are pushed with the shader; push constants are read from the right place | see [PERFORMANCE.md](PERFORMANCE.md) | artificial, defect |
| 0025 | HiZ, and a shortcut for textures without alpha | "Implement gfx7 HiZ" had been pending since the driver began, and a 2022 clean-up also removed the lines that registered HiZ for the next generation | artificial, defect |
| 0026 | multisampled image views that start after the first layer | as in OpenGL, above | hardware |
| 0027 | multiview with indirect draws (mandatory since 1.1); waiting for an event signalled after submission (since 1.0) | the driver had a "not implemented" notice and went on, drawing wrongly or copying old data | hardware |
| 0028 | reloads constants when switching between drawing and computing; ignores empty dispatches; respects the size in `vkCmdBindIndexBuffer2`; no logic operations on formats that cannot do them | compute constants share internal memory with vertices, so a draw between two dispatches erased them. An empty dispatch hung the chip | defect |
| 0029 | storage image reads in vertex, tessellation and geometry shaders; input attachment arrays; `OpQuantizeToF16`; alpha to coverage; sample count without attachments; null integer texels; `VkPipelineCreateFlags2`; order between copying and resetting queries | found by running every group of the conformance tests | missing, defect |
| 0030 | uncompressed views of compressed 3D textures | `vkCreateImageView` crashed the program. The driver now checks that the slices line up, and gives an empty image when they do not | missing |
| 0031 | an image read with a format other than its own no longer hangs the chip | the conformance tests do it on purpose in 2,268 cases | defect |
| 0032 | uniform buffers are right when a program enables `nullDescriptor` without `robustBufferAccess` | the protection mask was filled in one of two cases. It was harmless until patch 0024 took the fast path; Blender showed it | defect, woken by ours |
| 0033 | 10-bit vertex formats | the chip cannot read them, the compiler already converted them, and Vulkan never asked it to | missing |
| 0034 | drawing to the planes of a video image | all three planes went to the first one | defect |
| 0035 | image reads without a declared format; the right cache after a barrier | the chip reads only simple 32-bit formats that way and **hangs** on others; reads now go through the texture unit. It is not announced, because reading and writing the same image in one shader is not covered | defect |
| 0036 | `B5G6R5`, `B4G4R4A4` and `A1B5G5R5` are no longer announced for storage images and texel buffers; `RGB16F` buffers work | the first three need a channel swap that writes do not do; the last used the rule for images | defect |
| 0037 | `INTEL_NO_HW=1 INTEL_DEBUG=bat` prints commands without running them | a tool to study a program that would hang the chip | tool |
| 0038 | an execution-only barrier waits; integer cube maps; channels missing from an integer format, outside the border | the driver emitted nothing without an access type; the chip's cube mode is wrong for integers | defect |
| 0039 | drawing with a null index buffer reads zero | the whole command was skipped, and the chip used whatever indices came before | defect |
| 0040 | one scalar of the push constants, chosen by a variable index in a vertex shader | four values were read at once, and at the end of a register the read crossed into the next | defect |
| 0041 | 8-bit and 16-bit integers: arithmetic, buffers, uniform buffers, push constants, and 16-bit storage of half floats | see [HARDWARE.md](HARDWARE.md) | hardware |
| 0042 | 256 bytes of push constants (there were 128); `VK_KHR_load_store_op_none` | it had only to be announced and tested; the second needed a new case when copying the clear colour | artificial |
| 0043 | the heap of 2,048 samplers that DXVK 3 uses | see [HARDWARE.md](HARDWARE.md). Announced to DXVK only | hardware |
| 0044 | `VK_KHR_pipeline_library` | by itself it asks for no code, and the driver for newer chips announces it the same way. DXVK 2.7 requires it | artificial |

## Memory protection

On this generation every process shares one table of graphics memory; that is how the hardware and the kernel driver work, and no patch here changes it. It
makes accesses outside a buffer worse than usual, because the neighbour may belong to another program. Patches 0015 and 0021 close three gaps in the
robustness that the APIs promise to programs:

| Gap | Now |
|---|---|
| writing to a null image really wrote to address 0 of the graphics memory, and reading returned what was there | reads give zero, writes are discarded |
| reading a uniform buffer at a constant position past its end returned the memory that follows, up to 16 times its size | zero from the exact limit on, with no extra instruction |
| the scratch space of compute shaders could be smaller than needed | always enough |

The loose limit came from how the buffer is described: in bytes, because the sampler needs that, while block reads check the limit in groups of 16 bytes. Each
uniform buffer now has a second description, used by block reads only, and only when the program asks for protection.

## What real programs found

The conformance samples were already passing when real programs showed five more defects:

| Program | What one saw | Patch |
|---|---|---|
| Blender 5.3, Vulkan | black screen | 0032 |
| Blender 5.3, Vulkan | black floor, no highlights | 0033 |
| `ffmpeg`, blur and rotate filters | the chip hung, with the official driver too | 0035 |
| `ffmpeg` with `libplacebo` | green, overlapping picture, with the official driver too | 0034 |
| Direct3D 12 in Wine | wrong occlusion query, in the official driver | 0019 |
