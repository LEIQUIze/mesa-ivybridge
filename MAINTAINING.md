# Maintaining mesa-ivybridge

For whoever looks after the project, today or later. CI builds, packages and publishes everything; only testing the driver needs an Ivy Bridge computer.

## Reviewing a change

1. CI has to be green: the series applies to the official source, the packages build in a clean container, install next to the official Mesa, and leave nothing behind.
2. **CI cannot test the driver.** A change to a patch needs results from a real chip: which tests, how many passed, failed and were skipped, and the same with the official driver.
   [docs/TESTING.md](docs/TESTING.md) says how to choose them, and which ones hang the chip.
3. `packaging/arch/ivb-driver` runs as root at boot. Ask what happens if the computer freezes at each line, and whether it still comes back with a picture.
4. A feature that is announced and does not work is worse than one that is missing.
5. Do not run code from a pull request on a computer you care about.

## Moving to another version of Mesa

1. Get the archive and its SHA-256 from Mesa's announcement. Put both in `packaging/arch/PKGBUILD` and `update-checksums.sh`, and the name in the workflows.
2. Unpack it, make it a Git repository, and apply the series with `git am -3`. Resolve conflicts patch by patch, and drop what Mesa has fixed.
3. `git format-patch` into `patches/`, update `patches/series`, run `packaging/arch/update-checksums.sh`.
4. Test on a real chip before anything else.

## Making a release

The version is Mesa's version, the number of patches and the package revision: `26.3.2.44-3`.

1. Set `pkgrel` in the PKGBUILD, run `update-checksums.sh`, update `sbom.spdx.json`, and describe the version in `CHANGELOG.md`, in a section `## VERSION - DATE`.
2. Merge, and wait for both workflows on `main`.
3. `git tag -a vVERSION -m "mesa-ivybridge VERSION" && git push origin vVERSION`

GitHub repeats every check on that commit, builds the packages in a clean container, and publishes a **pre-release** with checksums, the exact source of Mesa and a signed statement
of origin. If any check fails, nothing is published. Do not move a tag that was pushed; the release stops if the tag no longer points to what was tested.

4. Install those files on an Ivy Bridge computer, reboot, and run `ivb-driver test`. Then say so in the notes of the release.

A release stops being a pre-release when its own files have been confirmed on a real chip by more than one person.

## The repository

`main` is protected against deletion and rewriting. The actions and the build container are fixed by commit or digest (the Arch packages inside the container are the current ones: Arch has no other kind), and Dependabot proposes updates every month. No secrets are stored here.

Nothing from this project goes to Mesa by the hand of an agent: see [docs/UPSTREAM.md](docs/UPSTREAM.md).

## Handing it over

If the maintainer disappears, the licences let anybody continue. Fork it, keep the notices and [AUTHORS.md](AUTHORS.md), and say in the README that it is a continuation. People who
contribute regularly and review well can be invited as maintainers; ask in an issue.
