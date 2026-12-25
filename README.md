# mesa-ivybridge

[![ci](https://github.com/LEIQUIze/mesa-ivybridge/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/LEIQUIze/mesa-ivybridge/actions/workflows/ci.yml)
[![package](https://github.com/LEIQUIze/mesa-ivybridge/actions/workflows/package.yml/badge.svg?branch=main)](https://github.com/LEIQUIze/mesa-ivybridge/actions/workflows/package.yml)
[![version](https://img.shields.io/github/v/release/LEIQUIze/mesa-ivybridge?include_prereleases&label=version)](https://github.com/LEIQUIze/mesa-ivybridge/releases)
[![licences](https://img.shields.io/badge/licences-MIT%20(patches)%20%7C%20GPL--3.0--or--later%20(tools)-blue)](LICENSE.md)

[Português](README.pt-BR.md) · **[Download](https://github.com/LEIQUIze/mesa-ivybridge/releases)** · [Install](#install-on-arch-linux) · [Going back](#going-back) · [What works, what fails](docs/CAPABILITIES.md) · [Report a problem](https://github.com/LEIQUIze/mesa-ivybridge/issues/new/choose)

A series of 44 patches for [Mesa](https://www.mesa3d.org/) 26.3.2 that brings its OpenGL and Vulkan drivers for **Intel Ivy Bridge** graphics (HD 2500 and
HD 4000, from 2012) closer to what current programs expect, and a package that installs the result next to your distribution's Mesa.

| | Mesa 26.3.2 on Ivy Bridge | with these patches |
|---|---|---|
| OpenGL | 4.2 | 4.6 |
| OpenGL ES | 3.0 | 3.2 |
| Vulkan | 1.2 | 1.3 |
| DXVK 2.6, 2.7 and 3.2 (Direct3D 9 to 11) | refuse the driver | run the tests we have |
| Blender 5.3 | does not start | renders in OpenGL and Vulkan |

**These are the versions the driver announces, not a certification.** Khronos has not certified it, and we know of [failing tests](docs/CAPABILITIES.md).
Most of what the chip cannot do is done by the driver or by extra shader code, not by new hardware.

**The drivers are Mesa's work.** `crocus`, `hasvk`, the `elk` compiler and everything around them were written by Mesa's developers over more than
fifteen years. This project changes 50 files on top of that. It is not part of Mesa, and Mesa has not reviewed it.

## Is it for me?

| | |
|---|---|
| Developed and tested on | HD Graphics 4000 (GT2) of a Core i3-3227U, Arch Linux, kernel 7.3 |
| HD 2500 (GT1), and Ivy Bridge desktops | should behave the same; **untested** |
| Computers with a second graphics card (AMD, or NVIDIA on nouveau) | **do not install**: this Mesa has no driver for the other card |
| Bay Trail, Haswell, Broadwell and older chips | the patches touch code they share; **untested, do not use there** |
| How long the drivers have been in use | one day at the first publication (since 24 December 2026), on one computer |

To see what you have: `lspci -nn | grep -iE 'vga|3d|display'`. Ivy Bridge graphics show one of `[8086:0152]`, `[8086:0156]`, `[8086:015a]`, `[8086:0162]`, `[8086:0166]` or
`[8086:016a]`, and nothing else should be listed.

If the Mesa you have does what you need, stay with it.

## Install on Arch Linux

**No computer has booted with this package yet.** It installs and draws on a real HD 4000, in 64 and 32 bits, and the drivers in it are not new: when GitHub built it on
25 December, the libraries were, byte for byte, those in use on our HD 4000 since the day before ([how we know](docs/TESTING.md#the-files-that-github-builds)). What has
not been proved is what surrounds them at boot: the test before the login screen. Know [how to go back](#going-back) before you start.

Download `mesa-ivybridge-…-x86_64.pkg.tar.zst` and `SHA256SUMS` from the [latest release](https://github.com/LEIQUIze/mesa-ivybridge/releases), then:

```sh
sha256sum -c SHA256SUMS --ignore-missing
sudo pacman -U mesa-ivybridge-*.pkg.tar.zst
```

**For 32-bit programs too** (Steam and most games under Wine), download `lib32-mesa-ivybridge-…-x86_64.pkg.tar.zst` as well. It needs the
[multilib repository](https://wiki.archlinux.org/title/Official_repositories#multilib), which you already have if Steam is installed. Install both together:

```sh
sudo pacman -U mesa-ivybridge-*.pkg.tar.zst lib32-mesa-ivybridge-*.pkg.tar.zst
```

The official `mesa` package stays installed and untouched. The patched driver lives in `/usr/lib/mesa-ivybridge` and is placed first in the library
search path, but only if every graphics chip in the computer is an Ivy Bridge and a drawing test passes. The test is repeated at every boot, before the login
screen: if it fails, that boot uses the official driver and says so; if it freezes the computer, the next boot uses the official driver until you decide.

**Check that it works:** log out and in again, then run `ivb-driver status` and `ivb-driver test`.

To build the packages yourself, clone this repository and run `makepkg -s` in `packaging/arch` (about an hour on a dual-core Ivy Bridge).

## Going back

| To | Run |
|---|---|
| see which driver is in use | `ivb-driver status` |
| go back to the official driver | `sudo ivb-driver original` |
| use the patched one again | `sudo ivb-driver patched` |
| run one program with the official driver | `ivb-driver with-original program` |
| uninstall | `sudo pacman -R mesa-ivybridge`, or `sudo pacman -R lib32-mesa-ivybridge mesa-ivybridge` if you installed both |

**Black screen after booting?** Restart, and in the boot menu press `e` on the entry you use. Then add ` ivb.driver=original`:

- in GRUB, to the end of the line that starts with `linux`, and press Ctrl+X;
- in systemd-boot, to the end of the only line shown, and press Enter.

It is valid for that boot only. Once you are in, run `sudo ivb-driver original`.

## Other distributions

Run this in the folder that contains your clone of this repository. It applies the patches to the official source and builds only the two drivers:

```sh
(set -e
curl -O https://archive.mesa3d.org/mesa-26.3.2.tar.xz
echo "a517285df253e605b5f5cb3ed600c2b2d44540e32ce46aa118d244bec89b103d  mesa-26.3.2.tar.xz" | sha256sum -c
tar xf mesa-26.3.2.tar.xz && cd mesa-26.3.2
while read -r p; do patch -Np1 -i "../mesa-ivybridge/patches/$p"; done < ../mesa-ivybridge/patches/series
meson setup build --buildtype=release -Dgallium-drivers=crocus -Dvulkan-drivers=intel_hasvk -Dplatforms=x11,wayland --prefix="$HOME/mesa-ivb" --libdir=lib
ninja -C build install)
```

[docs/BUILDING.md](docs/BUILDING.md) explains how to try the result in one program without installing it.

## What to expect

- In our synthetic scenes, with only the driver changed, Vulkan is 2.2 to 5.9 times as fast as before when filling the screen is the bottleneck, and 1.2 times
  with thousands of small draws. OpenGL is about as fast as before: more complete, not faster.
  [docs/PERFORMANCE.md](docs/PERFORMANCE.md) has the numbers and their limits.
- A game limited by the processor gains nothing.
- VKD3D-Proton (Direct3D 12 on Vulkan) **does not work** and will not: it needs far more resources per shader than the roughly 240 this chip can address.
- To programs that call themselves DXVK, and only to them, the driver announces `descriptorIndexing`, although it supports just the part that DXVK uses. **That does
  not follow the Vulkan specification**; without it DXVK 3 refuses to run.
- Commercial games have not been tested.

## Documentation

- [docs/PATCHES.md](docs/PATCHES.md): what each patch does and why
- [docs/CAPABILITIES.md](docs/CAPABILITIES.md): features, conformance test results, known failures
- [docs/HARDWARE.md](docs/HARDWARE.md): what the chip lacks, how each gap was worked around, what was tried and failed
- [docs/PERFORMANCE.md](docs/PERFORMANCE.md), [docs/BUILDING.md](docs/BUILDING.md), [docs/TESTING.md](docs/TESTING.md)
- [docs/UPSTREAM.md](docs/UPSTREAM.md): why this is not in Mesa, and how a person could take parts of it there
- [MAINTAINING.md](MAINTAINING.md), [ROADMAP.md](ROADMAP.md), [CHANGELOG.md](CHANGELOG.md), [CONTRIBUTING.md](CONTRIBUTING.md), [SECURITY.md](SECURITY.md)

**Please do not report problems with this build to Mesa.** Check first whether they happen with the official Mesa; if not, report them here.

## Licence and authorship

The patches are under the MIT licence, the same as every Mesa file they change. MIT also allows closed-source derivatives; we follow Mesa's choice for
Mesa's code. The tools, tests and documentation written for this project are under the [GNU GPL, version 3 or later](LICENSES/GPL-3.0-or-later.txt). [LICENSE.md](LICENSE.md) has the map.

The project was started and is directed by [LEIQUIze](https://github.com/LEIQUIze). Most of the patches and text were written by an AI model under that
direction (Mesa asks agents to mark such text with the word "biblioklept"). [COPYRIGHT.md](COPYRIGHT.md) says what that means, and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) names whose work this stands on.
