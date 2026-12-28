# Mesa Ivy Bridge — Vulkan and OpenGL on Intel HD Graphics 4000 under Linux

[Português do Brasil](README.pt-BR.md) · [Compatibility](#is-it-for-me) · [DXVK](#dxvk-compatibility-on-intel-hd-4000) · [Install](#install-on-arch-linux) · [Troubleshooting](docs/TROUBLESHOOTING.md) · [Recovery](#going-back)

With these 44 patches for [Mesa](https://mesa3d.org/) 26.3.2, HasVK reports Vulkan 1.3 and Crocus reports OpenGL 4.6 on the tested Intel HD 4000. The Arch Linux package installs alongside distribution Mesa and can switch the system-wide default driver.

> **Experimental pre-release v26.3.2.44-3.** No Khronos certification. Rendering errors and GPU hangs are possible. Boot-time checks before login remain unverified with these packages. Read the [security notes](SECURITY.md) and save the [black screen recovery steps](#going-back) before installing.

## Reported API versions on HD 4000

| API | Mesa 26.3.2 on Ivy Bridge | with these patches |
|---|---|---|
| OpenGL | 4.2 | 4.6 |
| OpenGL ES | 3.0 | 3.2 |
| Vulkan | 1.2 | 1.3 |

See the [known test failures](docs/CAPABILITIES.md#known-failures).
Most of what the chip cannot do is done by the driver or by extra shader code, not by new hardware.

**The drivers are Mesa's work.** `crocus`, `hasvk`, the `elk` compiler and everything around them were written by Mesa's developers over more than
fifteen years. This project changes 50 files on top of that. It is not part of Mesa, and Mesa has not reviewed it.

## Is it for me?

| Hardware | Evidence |
|---|---|
| Developed and tested on | HD Graphics 4000 (GT2) of a Core i3-3227U, Arch Linux, kernel 7.3 |
| HD 2500 (GT1), and Ivy Bridge desktops | **untested** |
| Computers with a second GPU | **do not install**: this Mesa has no driver for the other card |
| Bay Trail, Haswell, Broadwell and older chips | the patches touch code they share; **untested, do not use there** |
| How long the drivers have been in use | one day at the first publication (since 24 December 2026), on one computer |

```sh
lspci -nn | grep -iE 'vga|3d|display'
```

The hardware check recognizes `8086:0152`, `8086:0156`, `8086:015a`, `8086:0162`, `8086:0166` and `8086:016a`. A matching ID identifies the family. Only the machine above was tested. If your distribution’s Mesa works for you, keep it.

## DXVK compatibility on Intel HD 4000

DXVK 2.6.2, 2.7.1 and 3.2.1 passed the project’s Direct3D 9 and 11 checks in 32 and 64 bits. These checks do not establish commercial game compatibility. The driver advertises `descriptorIndexing` to DXVK despite implementing only a subset. This violates the specification. VKD3D-Proton (Direct3D 12) does not work here.

Blender 5.3.1 rendered with both OpenGL and Vulkan in the [published tests](docs/CAPABILITIES.md#programs). If DXVK still rejects the GPU, [check the driver and application architecture](docs/TROUBLESHOOTING.md#dxvk-and-32-bit-applications).

The patches do not automatically receive Mesa security fixes. Shared graphics memory does not isolate untrusted applications.

## Install on Arch Linux

The packages passed 64-bit and 32-bit drawing tests in a container with access to real HD 4000 hardware. The [package tests](docs/TESTING.md#the-files-that-github-builds) did not exercise boot recovery. Save your work and use a test machine.

From [pre-release v26.3.2.44-3](https://github.com/LEIQUIze/mesa-ivybridge/releases/tag/v26.3.2.44-3), download `SHA256SUMS` and the 64-bit package below into an empty directory. For 32-bit applications, enable [multilib](https://wiki.archlinux.org/title/Official_repositories#multilib) and download the matching `lib32` package before checking. Require `OK` for **each** package you plan to install.

```sh
sha256sum -c SHA256SUMS --ignore-missing
```

Choose **one** command for the packages you verified.

64-bit only

```sh
sudo pacman -U mesa-ivybridge-26.3.2.44-3-x86_64.pkg.tar.zst
```

Both 64-bit and 32-bit

```sh
sudo pacman -U mesa-ivybridge-26.3.2.44-3-x86_64.pkg.tar.zst lib32-mesa-ivybridge-26.3.2.44-3-x86_64.pkg.tar.zst
```

The installer checks the hardware and runs a drawing test before giving the patched driver priority. Log out and back in.

| Command | What it tells you |
|---|---|
| `ivb-driver status` | The system selection and the saved choice. They can differ. |
| `ivb-driver test` | Whether the patched driver can draw, even when the original is active. |

[Interpret the results](docs/TROUBLESHOOTING.md#which-driver-is-active) before launching the application.

To build the packages yourself, clone this repository and run `makepkg -s` in `packaging/arch` (about an hour on a dual-core Ivy Bridge).

## Going back

For rendering errors, switch back to the original driver. The change applies to new processes. Log out and back in for the desktop and check `ivb-driver status`.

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
- [DXVK limitations](#dxvk-compatibility-on-intel-hd-4000) apply even when Vulkan initialization succeeds.

## Documentation

[Release files](https://github.com/LEIQUIze/mesa-ivybridge/releases/tag/v26.3.2.44-3) · [CI results](https://github.com/LEIQUIze/mesa-ivybridge/actions/workflows/ci.yml) · [Package checks](https://github.com/LEIQUIze/mesa-ivybridge/actions/workflows/package.yml) · [Report a problem](docs/TROUBLESHOOTING.md#report-a-failure)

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
