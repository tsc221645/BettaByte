# Contributing

Read the documentation in `docs/` before proposing implementation work. Keep simulation independent from graphics APIs, preserve deterministic behavior when seeds are supplied, and do not add dependencies without documenting the decision.

## Branches and pull requests

Create a short-lived branch from current `main`, such as `feat/betta-animation`,
`fix/ascii-textures`, or `docs/build-instructions`. Open a pull request against
`main`; keep it focused and explain the resulting behavior and verification.

Before requesting a merge, run:

```text
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
git diff --check
```

Format C++ sources with clang-format 18 using the repository configuration.
Rendering changes also need an actual application capture and visual inspection;
unit tests alone do not establish correct graphics output.

The intended main-branch policy requires passing Linux/Windows builds, quality,
and sanitizer jobs, an up-to-date PR branch, and resolved review conversations.
Use squash merges with a descriptive title such as `fix: restore ASCII texture bindings`.
Do not force-push or delete `main`. Delete merged feature branches.

Mandatory approvals are initially zero to allow the sole maintainer to merge
their own PRs. When another trusted maintainer can review, require one approval
and consider mandatory code-owner approval. Never lower checks just to merge a failure.

See [branch protection setup](docs/development/branch-protection.md) for the
remote configuration, activation procedure, and verification steps.
