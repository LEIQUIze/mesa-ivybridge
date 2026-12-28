# Intel HD 4000 on Linux — Vulkan, DXVK and driver recovery

[Overview](../README.md) · [Português](TROUBLESHOOTING.pt-BR.md) · [Arch packages](../README.md#install-on-arch-linux) · [Security](../SECURITY.md)

For the [v26.3.2.44-3 packages](https://github.com/LEIQUIze/mesa-ivybridge/releases/tag/v26.3.2.44-3). A source build uses a [different selection mechanism](BUILDING.md). Save your work before drawing tests.

**Black screen or a frozen desktop?** Use the [boot recovery steps](../README.md#going-back) first. Do not keep retrying a test that hung the machine. The published package tests did not include recovery at boot.

## Which driver is active?

Run `ivb-driver status`. The first line compares library selection with the saved choice. The system selection comes from the loader cache for 64-bit EGL. It cannot tell you what every process has loaded.

| Observation | Interpretation and next step |
|---|---|
| `driver in use: original` and `saved choice: patched` | Read the notice and per-library lines. A failed startup check or a one-boot override can leave the original active. Keep it if a test failed. |
| `all in place` | The checks agree with the saved selection. That selection can also be `original`. |
| `NOT FOUND` or `something is out of place` | Check which architecture and library are affected. An absolute path in a Vulkan or EGL manifest may bypass the selection. Avoid changing system files by hand. |
| `ivb-driver test` succeeds | This tests the patched libraries directly. It does not identify the active desktop driver or validate a game. |

After a change, restart the application. Log out and back in for the desktop. If installed, use `vulkaninfo --summary` for Vulkan and `glxinfo -B` for OpenGL on GLX. Check the device and driver, looking for `26.3.2-ivb44` in the packaged build. A software renderer does not establish hardware acceleration on the HD 4000.

## DXVK and 32-bit applications

A 64-bit Vulkan check cannot validate a 32-bit Wine process. Check the 32-bit lines of `ivb-driver status`. Without `lib32-mesa-ivybridge`, 32-bit programs use the original libraries. Review the [paired packages and multilib requirements](../README.md#install-on-arch-linux). A Flatpak runtime can also differ from the host.

If the driver is detected but DXVK rejects it, compare the exact version and API with the [tested cases](CAPABILITIES.md#programs). This build implements only part of the descriptor indexing feature advertised to DXVK. Vulkan 1.3 alone cannot establish compatibility. Direct3D 12 through VKD3D-Proton does not work in this release.

## Incorrect geometry, colors or textures

If safe, compare one trusted native application with `ivb-driver with-original program`, replacing `program` with its executable and preserving the same scene and settings. Check the [known failures](CAPABILITIES.md#known-failures). Do not repeat a GPU hang. Restore the distribution driver with `sudo ivb-driver original` and follow the [removal steps](../README.md#going-back).

## Report a failure

If the issue occurs only with these patches, [report it here](https://github.com/LEIQUIze/mesa-ivybridge/issues/new/choose). Include GPU, package version, application bitness, API and the outcome with the original driver. Redact paths and personal data. Do not attach whole logs or dumps. Report security concerns [privately](../SECURITY.md).
