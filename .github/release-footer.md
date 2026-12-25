
### Before you install

**This is a pre-release, for Ivy Bridge graphics only** (HD 2500 and HD 4000). The versions of OpenGL and Vulkan are what the driver announces; Khronos has not certified it. [What works, what fails](https://github.com/LEIQUIze/mesa-ivybridge/blob/main/docs/CAPABILITIES.md).

GitHub built these packages and tested installing and removing them, but it has no Ivy Bridge. **These packages have not been through a boot on a real one yet.** The same patches have been in use on one computer since 24 December 2026.

| File | For |
|---|---|
| `mesa-ivybridge-…-x86_64.pkg.tar.zst` | Arch Linux, 64-bit programs |
| `lib32-mesa-ivybridge-…-x86_64.pkg.tar.zst` | Arch Linux, 32-bit programs (Steam, Wine). Needs the first one |
| `mesa-ivybridge-…-patches.tar.gz` | the series, to apply to Mesa 26.3.2 in any distribution |
| `mesa-26.3.2.tar.xz` | the exact source of Mesa these packages were built from, as published by Mesa |
| `mesa-ivybridge-…-source.tar.gz` | this repository at this version, with the package recipe |
| `mesa-ivybridge-….spdx.json` | inventory of components and licences |
| `SHA256SUMS` | `sha256sum -c SHA256SUMS --ignore-missing` |

To check that a file was built here, from this code: `gh attestation verify FILE --repo LEIQUIze/mesa-ivybridge`

[Install](https://github.com/LEIQUIze/mesa-ivybridge#install-on-arch-linux) · **[Black screen, or going back](https://github.com/LEIQUIze/mesa-ivybridge#going-back)** · [Report a problem](https://github.com/LEIQUIze/mesa-ivybridge/issues/new/choose) (here, not to Mesa)
