# The chip, and how its gaps are worked around

Ivy Bridge graphics are Intel's generation 7. Intel published the *Open Source HD Graphics Programmer's Reference Manual* for it in 2012, and Mesa's source is the
best commentary on it. This page covers what the patches rely on; statements marked *measured* come from small test programs of ours, some of them in `tests/probes`.

## Buffer addresses without 64-bit pointers (patch 0008)

`bufferDeviceAddress` lets a shader read any address. This chip has no message that takes a 64-bit address.

1. Buffers that ask for an address get a fixed place in a 1 GB window of graphics memory, from `0x40000000` on. The kernel accepts that even though all processes
   share the address table (*measured*: `pin.c`, with two processes at the same address).
2. One surface descriptor covers the whole window. "Read pointer P" becomes "read at P minus the start of the window" with ordinary buffer messages.
3. Pointers are pairs of 32-bit integers, as in Mesa's driver for the Raspberry Pi.

Limits: 1,008 MB for all buffers with an address, no capture and replay of addresses, and two programs that use them at the same time take turns in graphics
memory, at about 0.1 ms per turn.

## A command processor that cannot count (patches 0003, 0019, 0027)

Later chips can add, multiply and wait for a value inside the command stream. This one cannot, so query results in OpenGL are computed by the processor, and in Vulkan by
small internal compute shaders. The same shaders handle indirect draws with multiview and events signalled after submission. Waiting for an event is a shader in a loop: an event that
is never signalled keeps the chip busy until the kernel resets it.

## Small integers (patch 0041)

The chip has byte messages for ordinary buffers, no 8-bit arithmetic and almost no 16-bit arithmetic.

- **Arithmetic:** 16-bit in fragment and compute shaders, where the compiler already knew how; 32-bit and then truncated in the other stages.
- **Uniform buffers and push constants in vertex shaders:** a 32-bit read and a shift.
- **Buffer addresses:** the byte message treats the 1 GB window as out of bounds. Reads become an aligned read and a shift; writing a byte takes two atomic operations
  (clear, then set), which do not disturb a neighbouring byte written by another thread.
- **Half floats** are converted by the chip's own instructions, with the requested rounding. Arithmetic on them (`shaderFloat16`) is not offered.

## DXVK's heap of 2,048 samplers, on a chip that sees 16 (patch 0043)

DXVK 3 keeps every sampler in one list, and each shader picks its own by number. A shader stage of this chip sees a table of 16.

- **What does not work:** pointing the table elsewhere through the message header, as later chips do. The field is ignored here (*measured*).
- **What works:** the number always comes from the push constants, which the driver knows at draw time. The compiler recognises that calculation and reserves a place in the
  table of 16; the driver reads the number and copies the sampler there, and rebuilds the table only when a number changes. Direct3D 11 allows exactly 16 samplers per
  stage, so they always fit.
- **Why only DXVK sees it:** an index that does not come from the push constants cannot work, and then creating the shader fails with an error. Replacing a
  sampler between recording and submitting has no effect either. DXVK does neither, but the Vulkan specification allows both, so programs with another engine
  name are told that the feature does not exist. Announcing it to DXVK is a deliberate departure from the specification.

## Uniform buffers with exact limits (patch 0021)

Block reads check the limit in units of 16 bytes when the buffer is described in bytes. A second description, in the units block reads expect, makes the check exact at no cost in the
shader.

## Silicon defects that need a detour

| Defect | Detour |
|---|---|
| `textureGather` with comparison and mirrored repeat | the shader compares (OpenGL only; in Vulkan the sampler is known too late) |
| `textureGather` of integer cubes | read as normalised, converted back exactly |
| cube mode wrong for integer textures | the shader finds the face by itself |
| multisampled signed integers cannot be rendered | written as unsigned; the shader adjusts the value |
| odd triangles of a strip reach the geometry shader in another vertex order | strips become lists |
| reading an image without a declared format hangs on most formats | reads go through the texture unit |
| multisampled views must start at layer 0 | the shader adds the layer |

## What stays out of reach

| Item | Why |
|---|---|
| exact border colours for integer textures | the chip converts the border by a fixed rule (*measured*: `border-colour.c`) |
| logic operations on integer colours | normalised formats only; forcing it on RGBA32 hangs the chip |
| full `descriptorIndexing`, and with it VKD3D-Proton | about 240 resources and 16 samplers per stage |
| more than 16 freely chosen samplers in a shader | see above |

## Tried and dropped

| Attempt | Result |
|---|---|
| programming the integer border colour as a normalised fraction | closer, never exact in every format |
| blaming missing barriers, then merged reads, for errors with buffer addresses | both wrong; a draw was erasing the compute constants (patch 0028) |
| comparing command streams to find what hangs "8 samples, stencil and depth from the shader" | identical to the case that works, except for the stencil. Going further means hanging the chip on purpose |
| a private page for null images (first version of patch 0021) | the write stayed there and came back on reading; fixed in 0029 |
| sampling one conformance case in 650 | skipped whole small groups. Sampling by group found about 20 defects, and sampling by format 91 more failures |
| proving a new compiler path with the shader cache on | 471 cases "passed" with shaders compiled the old way. Test with `MESA_SHADER_CACHE_DISABLE=1` and read the generated code |
