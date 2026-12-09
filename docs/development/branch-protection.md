# Main branch protection

## Intended policy

- All changes reach `main` through pull requests, including the administrator's changes.
- Require the exact CI contexts `build (ubuntu-24.04)`, `build (windows-2022)`,
  `quality`, and `sanitizer` and require the PR branch to be up to date.
- Resolve review conversations before merging; enforce linear history.
- Disable force pushes and branch deletion; apply protection to administrators.
- Allow squash merges only and delete merged feature branches automatically.
- Keep required approvals at zero while the project has a sole maintainer.
  Code ownership requests review but does not impose an impossible self-approval.
  Increase this to one approval when an independent reviewer is available.

The settings payloads are `.github/main-protection.json` and
`.github/merge-settings.json`. They are configuration proposals, not self-enforcing
files: GitHub must receive them through an authenticated administrator.

## Activation

The public API inspection on 2026-12-09 reported `main` unprotected. The latest
inspected CI run, `48360945413`, passed all four configured checks. No authenticated
GitHub connection was available during preparation, so no remote settings were changed.

Install GitHub CLI and authenticate interactively, without pasting tokens into chat:

```powershell
gh auth login
```

Preview the policy from the repository root:

```powershell
.\scripts\protect-main.ps1
```

Activate it with repository administration access:

```powershell
.\scripts\protect-main.ps1 -Apply
```

If Windows blocks local scripts through its execution policy, use a process-only
override for this reviewed script; this does not change the machine's policy:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\protect-main.ps1 -Apply
```

If `gh` is not installed, install GitHub CLI first and reopen the terminal before
running `gh auth login`. Do not place tokens in repository files.

The script checks administration access, default branch, current protection, and
successful main-branch check contexts before writing. It refuses to overwrite an
existing protection policy. It then updates merge settings, applies branch protection,
and reads protection back to verify it. If protection fails after merge settings
succeed, it reports the failure and leaves the successful merge settings in place.

Alternatively, configure the same policy in GitHub Settings > Branches and Settings
> General > Pull Requests. Keep the required job names synchronized with the workflow.
Do not add path filters that prevent required checks from running on a pull request.

## Repository safeguards

CI uses read-only contents permissions, immutable action commit SHAs, checkout
without persisted credentials, job timeouts, and cancellation of superseded runs.
Dependabot proposes weekly GitHub Actions updates; updates still need CI and review.
The PR template asks for verification, rendering evidence, and licensing details.
CODEOWNERS assigns repository review ownership to `@tsc221645`.

No commits or pushes are made by the activation script. Workflow/template changes
become effective once committed and merged. This policy does not enforce signed
commits, enable a merge queue, or publish releases.
