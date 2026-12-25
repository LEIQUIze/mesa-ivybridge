# Building and trying

## Arch Linux

`packaging/arch/PKGBUILD` builds the 64-bit and 32-bit drivers. The `multilib` repository has to be enabled. The build takes about an hour on a dual-core Ivy Bridge and needs about 3 GB of
disk. Old laptops get hot during it: leave the vents free, or limit the work with `NINJAFLAGS=-j2 makepkg`.

It takes the patches from `patches/`, so build inside a clone of this repository.

## Anywhere else

Follow the commands in the README. Meson lists what is missing; the internal shaders need LLVM, Clang, libclc and the SPIR-V translator at build time only.

To try the result in one program, without installing it:

```sh
D=$HOME/mesa-ivb
LD_LIBRARY_PATH=$D/lib GBM_BACKENDS_PATH=$D/lib/gbm LIBGL_DRIVERS_PATH=$D/lib/dri \
VK_DRIVER_FILES=$(ls $D/share/vulkan/icd.d/intel_hasvk_icd*.json) program
```

In Arch, with the package installed, `IVB_MESA=$HOME/mesa-ivb ivb-gpu program` does the same.

To see which driver answered, look for `26.3.2-ivb44` in the output of `glxinfo -B` or `vulkaninfo --summary`. (Builds made by hand show plain `26.3.2`, unless you change the file `VERSION` as the
PKGBUILD does.)

## What the package installs

| Path | What |
|---|---|
| `/usr/lib/mesa-ivybridge`, `/usr/lib32/mesa-ivybridge` | the drivers |
| `/etc/ld.so.conf.d/00-mesa-ivybridge.conf` | puts them first; created and removed by `ivb-driver` |
| `/etc/mesa-ivybridge.conf` | the saved choice |
| `/usr/bin/ivb-driver`, `/usr/bin/ivb-gpu` | choice and diagnosis |
| `ivb-driver.service` | tests the driver at boot, before the login screen |
| `/var/lib/ivb-driver/testing` | exists only while the test runs |
| `/etc/OpenCL/vendors/00-ivb.icd` | lets Rusticl use the chip through Vulkan |
| `/var/lib/flatpak/extension/org.freedesktop.Platform.GL.host` | a link, so that Flatpak programs use the same driver |

Removing the package undoes it, except for empty folders under `/var/lib/flatpak` and a copy of `/etc/mesa-ivybridge.conf` (`.pacsave`) if you changed it.

`ivb-driver` refuses to switch the driver on when the computer has another graphics chip. If you know what you are doing, `sudo IVB_FORCE=1 ivb-driver patched` skips
that check, now and at every boot, until you choose again.
