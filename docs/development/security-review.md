# Security and release readiness review

Review date: 2026-12-11. Scope: pending Windows distribution, wallpaper, screen saver,
multi-monitor, profile, and release tooling changes. This is a bounded engineering
review, not a penetration-test certification or a guarantee that vulnerabilities
cannot exist.

## Findings addressed

- Configuration parsing already checked the 64 KiB file size. It now also bounds
  the actual read, protecting against growth after that metadata check, and rejects
  JSON nesting beyond 64 levels. A 10,000-level synthetic document is rejected and
  falls back to defaults without crashing.
- Profile names reject traversal, separators, excessive length, and Windows device
  names such as `CON`, `NUL`, `COM1`, and `LPT9`, regardless of host platform.
- Screen saver companion processes are assigned to a kill-on-close Windows job
  before execution. A failed thread resume terminates the suspended child and
  reports failure. Executable paths are explicit; configuration paths are quoted
  as Windows arguments rather than passed through a shell.
- Cppcheck's reference-return warning in the color selector referred to pointers
  to the caller's settings, not local color objects. The selector now returns
  those members directly through a bounded switch, removing both the ambiguous
  diagnostic and unchecked indexing.

## Dependency advisory assessment

OSV was queried for the exact fetched revisions:

| Dependency | Revision | Result |
| --- | --- | --- |
| raylib 5.5 | `c1ab645ca298a2801097931d1079b10ff7eb9df8` | CVE-2025-15533 and CVE-2025-15534 matched |
| nlohmann/json 3.11.3 | `9cca280a4d0ccf0c08f47a99aa71d1b0e52f8d03` | No OSV commit matches returned |

The raylib issues affect font atlas generation and external font loading:
[CVE-2025-15533](https://osv.dev/vulnerability/CVE-2025-15533),
[CVE-2025-15534](https://osv.dev/vulnerability/CVE-2025-15534), and the
[upstream font security work](https://github.com/raysan5/raylib/pull/5450).

BettaByte renders its own fixed glyph atlas and uses raylib's built-in bitmap font.
Bundled builds now explicitly disable external TTF and BDF support, compiling out
the affected atlas generator and the TTF parser. Symbol inspection verified that
`GenImageFontAtlas` and `stbtt_InitFont` are absent from the hardened Windows library.
The upstream version remains 5.5; an advisory scanner may still flag that base
version. This is removal of affected features, not an upstream version upgrade.

The release helper and packaging workflow force the bundled raylib build, so a
system-installed library cannot silently bypass this configuration. Other builds
using system raylib need an independent dependency assessment. No-match results
from OSV are not proof that a dependency has no vulnerabilities.

## Verification results

- Windows MinGW Debug: all six tests passed, including real settings interaction
  and native ASCII rendering tests.
- Windows MinGW Release: all four tests passed.
- Linux WSL: all four headless tests passed with AddressSanitizer, leak detection,
  and UndefinedBehaviorSanitizer enabled; no sanitizer errors were reported.
- Clang-format 18: all project C++ sources and headers passed.
- Clang-tidy 18: twenty enabled translation units completed without analysis
  failures. Existing readability/performance and API-shape warnings remain; this
  result does not mean a warning-free codebase.
- Cppcheck 2.18.0: exhaustive warning, performance, and portability analysis of
  twenty-two source/test files completed successfully with no findings.
- Gitleaks 8.30.1: no secret findings in the source snapshot selected for the PR
  or the existing 21-commit Git history. The downloaded scanner archive was checked
  against its official release checksum; scanner reports used redaction.
- Workflow/issue-form YAML and PowerShell scripts parsed successfully. Workflow
  actions use commit pins, read-only repository permissions, and checkout without
  persisted credentials. Packaging is manually dispatched and does not publish.
- Release packaging produced the installer, portable ZIP, Lively ZIP, and SHA-256
  checksums. Checksums and archive executable contents were checked locally.

Detailed generated logs are kept under ignored `build/` paths. Private reference
notes, build tools, downloaded archives, local settings, and compiled packages are
excluded from the PR source snapshot.

## Remaining acceptance work

GitHub CI still needs to validate the pushed revision on its Windows and Ubuntu
runners. Lively host integration, mixed DPI/resolutions, monitor hotplug, clean
machine installation/removal, and interactive Windows Screen Saver Settings remain
manual acceptance checks. Packages are unsigned and there is no automatic updater.
Do not describe this review as demonstrating zero vulnerabilities.
