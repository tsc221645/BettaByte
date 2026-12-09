[CmdletBinding()]
param([switch]$Apply)

$ErrorActionPreference = 'Stop'
$repo = 'tsc221645/BettaByte'
$projectRoot = Split-Path -Parent $PSScriptRoot
$protectionFile = Join-Path $projectRoot '.github/main-protection.json'
$mergeFile = Join-Path $projectRoot '.github/merge-settings.json'

if (-not $Apply) {
  Write-Output "Prepared policy for $repo/main (no remote changes made):"
  Get-Content -Raw -LiteralPath $protectionFile
  Get-Content -Raw -LiteralPath $mergeFile
  Write-Output 'Authenticate with gh auth login, then rerun with -Apply to activate.'
  return
}

if (-not (Get-Command gh -ErrorAction SilentlyContinue)) {
  throw 'Install GitHub CLI and run gh auth login with repository administration access.'
}

function Invoke-GitHubJson {
  param([string[]]$Arguments)
  $response = & gh api @Arguments
  if ($LASTEXITCODE -ne 0) { throw 'GitHub API request failed. No further changes attempted.' }
  return ($response | ConvertFrom-Json)
}

$metadata = Invoke-GitHubJson -Arguments @("repos/$repo")
if (-not $metadata.permissions.admin) { throw 'Repository administration access is required.' }
if ($metadata.default_branch -ne 'main') { throw 'Default branch changed; review the policy first.' }
$branch = Invoke-GitHubJson -Arguments @("repos/$repo/branches/main")
if ($branch.protected) {
  throw 'main already has protection. Inspect existing rules before replacing anything.'
}

$policy = Get-Content -Raw -LiteralPath $protectionFile | ConvertFrom-Json
$checks = Invoke-GitHubJson -Arguments @("repos/$repo/commits/main/check-runs?per_page=100")
foreach ($context in $policy.required_status_checks.contexts) {
  $latest = $checks.check_runs | Where-Object name -eq $context |
    Sort-Object started_at -Descending | Select-Object -First 1
  if (-not $latest -or $latest.conclusion -ne 'success') {
    throw "Required check '$context' is not successful on main. Resolve CI before activating."
  }
}

# Enable squash merges before requiring a linear history. If a later step fails,
# report the partial application instead of claiming protection was enabled.
$null = Invoke-GitHubJson -Arguments @('--method', 'PATCH', "repos/$repo", '--input', $mergeFile)
Write-Output 'Applied squash-only merging and automatic deletion of merged branches.'
$null = Invoke-GitHubJson -Arguments @('--method', 'PUT', "repos/$repo/branches/main/protection",
  '--input', $protectionFile)
$actual = Invoke-GitHubJson -Arguments @("repos/$repo/branches/main/protection")
$contexts = @($actual.required_status_checks.contexts)
foreach ($context in $policy.required_status_checks.contexts) {
  if ($contexts -notcontains $context) { throw "Verification failed: missing check '$context'." }
}
if (-not $actual.enforce_admins.enabled -or -not $actual.required_status_checks.strict -or
    -not $actual.required_pull_request_reviews -or
    -not $actual.required_linear_history.enabled -or
    -not $actual.required_conversation_resolution.enabled -or
    $actual.allow_force_pushes.enabled -or $actual.allow_deletions.enabled) {
  throw 'Protection readback differs from the intended policy; inspect GitHub settings.'
}
Write-Output 'Verified main protection: PRs, four CI checks, strict updates, resolved conversations,'
Write-Output 'linear history, admin enforcement, no force pushes, and no branch deletion.'
