# Relationship with Mesa

## Why this is not in Mesa

Mesa's rules for AI, in the `AGENTS.md` of its own source, forbid AI agents from contributing: no merge requests, no comments, no messages written by a model. Most of this series was written by an AI
model. We respect that, so nothing here has been sent to Mesa, and **no agent should send it**. Several patches are also too large, or too specific to one program, to fit there as they are.

The same rules ask that text written by an agent carry the word "biblioklept". This documentation was, so here it is.

It is a decision for Mesa to make about Mesa. The licence allows anyone to use these patches in their own builds.

## If you want to take a fix there

You are welcome to, as a person, in your own words, following
[Mesa's rules for submitting patches](https://docs.mesa3d.org/submittingpatches.html) and its rules on AI at the time. In practice that means understanding the defect, reproducing it, writing and testing
your own correction on hardware you have, and being able to defend it in review. Do not paste text from this repository as if it were yours, and say
that an AI model was involved if you start from one of these patches: Mesa asks for it.

The defects most likely to matter to others, because Haswell or Broadwell share the code (we have not tested those chips):

| Defect | Our patch |
|---|---|
| the availability of a query is read without its offset (`crocus`) | 0002 |
| default tessellation levels are misaligned without a control shader (`crocus`) | 0017 |
| HiZ is no longer registered in `hasvk` since a 2022 clean-up | 0025 |
| uniform buffers with `nullDescriptor` and without `robustBufferAccess` (`hasvk`) | 0032 |

If a defect has security consequences, use Mesa's confidential reporting instead of a public issue.

## Keeping up with new versions

The series is written for Mesa 26.3.2. For another version, apply it with `git am -3`, resolve what changed, and run the tests in [TESTING.md](TESTING.md). `hasvk` and `crocus` change little, so most releases
should need little work; that is an expectation, not a promise.
