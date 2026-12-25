# Contributing

Bug reports, test results from other Ivy Bridge machines, documentation fixes and code are all welcome. Results from an HD 2500 or from a desktop processor would help the most: nobody has tried
them.

**Never send anything from here to Mesa in this project's name, and never let an AI agent do it.** [docs/UPSTREAM.md](docs/UPSTREAM.md) explains why, and what a person can do.

[MAINTAINING.md](MAINTAINING.md) says how changes are reviewed.

## What a change needs

1. **Evidence from a real chip.** Say which one, which tests you ran, and paste the totals: pass, fail, skipped. Compare failures with the official driver.
2. **One subject per patch**, added at the end of `patches/series`, made with `git format-patch` on top of the previous ones. Leave comments and commit messages in the patches minimal, and explain the
   change in `docs/PATCHES.md`.
3. **Honest documentation.** Update `docs/CAPABILITIES.md` when a feature or a known failure changes. An announced feature that does not work is worse than a missing one.
4. No secrets, core dumps, raw logs or personal paths.

After changing files in `packaging/arch`, run `./update-checksums.sh` there.

## Licence of your contribution

You keep your copyright. By sending a change you agree that it is distributed under the licence of the file it touches, named at its top or, for
files without a header such as this one, in `REUSE.toml` (MIT for the patches, GPL-3.0-or-later for the rest), and you confirm that you have the right to send it. If you bring in code from elsewhere,
say where it comes from and under which licence, and keep its notices. There is no contributor agreement to sign.

## AI assistance

You may use AI tools; this project does. Say so in the pull request, and send only what you have read, understood and tested. You are responsible
for it, and you should be able to discuss it in review.
