# Security

Please use [private vulnerability reporting](https://github.com/LEIQUIze/mesa-ivybridge/security/advisories/new) for problems in the patches or in the package. If the official Mesa has the same problem, report it to Mesa,
[confidentially](https://docs.mesa3d.org/bugs.html).

This is a volunteer project. Expect an answer in days, not hours. Only the latest release receives fixes. **It does not follow Mesa's security updates by itself:** when Mesa releases one, this series stays on its version until somebody moves
it. Going back to the official driver is one command, `sudo ivb-driver original`.

## What to keep in mind

- On this generation, all processes share one table of graphics memory. A program that can send commands to the chip can reach the graphics memory of others. That is a property of the hardware and of the kernel driver, with or without these
  patches. Patch 0008 adds to it: with buffer addresses, an ordinary shader can reach a window of 1,008 MB of that table.
- Because of that, do not treat robust buffer access here as a barrier between programs that do not trust each other. Firefox refuses it for WebGPU because it is not
  certified, and that is a sensible default.
- `ivb-driver.service` runs a script as root at boot. It writes the files listed in
  [docs/BUILDING.md](docs/BUILDING.md), a notice in `/run` and, through `ldconfig`, the cache of the system's loader.
- The code has been reviewed only by AI models.
