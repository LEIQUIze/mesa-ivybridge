# Performance

The scenes are synthetic: each isolates one cost of the graphics chip. A game gains less, and nothing at all when the processor is the bottleneck. Measured on 24 December 2026, on one HD
Graphics 4000 in a laptop, both drivers in the same session, average of two runs. Milliseconds per frame; less is better.

## Direct3D in Wine, 1280x720

"Vulkan before" is the best Vulkan route that ran on the official driver (DXVK-Sarek 1.15, a fork for older hardware); "Vulkan now" is the official DXVK 2.6.2, which the official driver
refuses. For Direct3D 12 both columns use the same Wine, and only the driver changes.

| Scene | WineD3D (OpenGL), official | Vulkan before | Vulkan now | Before / now |
|---|---:|---:|---:|---:|
| Direct3D 11, 3,000 small draws | 48.6 | 8.1 | **7.5** | 1.1 |
| Direct3D 11, 40 textured screens | 9.8 | 25.2 | **10.5** | 2.4 |
| Direct3D 11, 40 screens, hidden pixels | 1.5 | 6.9 | **1.4** | 4.9 |
| Direct3D 11, 40 screens, all visible | 9.9 | 29.6 | **12.4** | 2.4 |
| Direct3D 9, 3,000 small draws | 11.1 | 12.4 | **7.3** | 1.7 |
| Direct3D 9, 40 textured screens | 9.3 | 24.7 | **9.7** | 2.6 |
| Direct3D 12, 3,000 small draws | | 15.9 | **13.7** | 1.2 |
| Direct3D 12, 40 textured screens | | 25.4 | **10.8** | 2.4 |

**Read it fairly:** the large gain is over the Vulkan of before. Against WineD3D, which already worked, DXVK wins clearly in Direct3D 11 with many draws, and ties or loses, by up to 25 %,
when filling the screen is the bottleneck.

## Vulkan alone, 40 screens with a depth buffer

| Scene | Official | Patched | Before / now |
|---|---:|---:|---:|
| 1 sample, hidden pixels | 6.2 | 1.2 | 5.1 |
| 1 sample, all visible | 25.3 | 10.4 | 2.4 |
| 4 samples, hidden pixels | 29.0 | 4.9 | 5.9 |
| 4 samples, all visible | 77.8 | 35.3 | 2.2 |

## OpenGL

Parity: between 7 % slower and 3 % faster, depending on the scene. The one constant loss is changing the uniform buffer before every draw, 5 % slower.

## Where the Vulkan time went (patches 0024 and 0025)

The same drawing took 2.6 times as much graphics time in Vulkan as in OpenGL. Three causes, all in software:

1. **A swizzle after every texture sample.** This chip cannot swap channels while sampling, so the shader does it, and it did so even when there was nothing to swap: 48 of the 64
   instructions of the shader we measured. Now it tests once and skips.
2. **Constants fetched from memory.** The chip can deliver up to four ranges of constants together with the shader. The OpenGL driver used that and the Vulkan driver did not.
3. **No HiZ.** Every pixel read and wrote depth in main memory. The chip keeps a summary per 8x4 block that avoids it; the OpenGL driver had used it for years.

## Size

46 MB on disk for the 64-bit package and 48 MB for the 32-bit one. In the same tests, OpenGL uses 59 MB of memory against 87 MB with Arch's build, which loads LLVM; Vulkan uses 11 MB in both.
