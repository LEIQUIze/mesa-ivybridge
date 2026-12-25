# Changelog

A version is Mesa's version, the number of patches and a revision, as in the package: `26.3.2.44-3`.

## 26.3.2.44-3 - 2026-12-25

First public release. The patches are the same, byte for byte apart from their headers, as those of the package in private use since 24 December 2026. New for this release: tools and messages in English,
patches applied from the list in `patches/series`, a check of the chip and a drawing test before the driver is switched on, and protection against a test that
freezes the computer.

The recipe now lists everything it needs: before, it worked only on a computer that already had libXrandr, Mesa and the Vulkan loader for both architectures.

GitHub builds these packages in a clean container and tests installing, switching and removing them. The graphics libraries it built on 25 December are the same, byte for byte, as those in private use
since the day before. Installing, drawing, switching and removing also work in a clean Arch Linux system with a real HD 4000, in 64 and 32 bits. No computer has booted with this package yet.
