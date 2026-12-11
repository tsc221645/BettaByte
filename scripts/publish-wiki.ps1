[CmdletBinding()]
param([switch]$Publish)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$source = Join-Path $root 'docs/wiki'
$checkout = Join-Path $root 'build/wiki'
$remote = 'https://github.com/tsc221645/BettaByte.wiki.git'
$wiki = 'https://github.com/tsc221645/BettaByte/wiki'
$pages = @(Get-ChildItem -LiteralPath $source -Filter '*.md' -File)
if (!$pages.Count -or !(Test-Path (Join-Path $source 'Home.md'))) { throw 'Wiki source pages are missing.' }
$slugs = @($pages | ForEach-Object BaseName)
foreach ($page in $pages) {
  $contents = Get-Content -LiteralPath $page.FullName -Raw -Encoding UTF8
  foreach ($match in [regex]::Matches($contents, '\]\(([^)]+)\)')) {
    $target = $match.Groups[1].Value
    if ($target -match '^[a-zA-Z][a-zA-Z0-9+.-]*:' -or $target.StartsWith('#')) { continue }
    $slug = ($target -split '#', 2)[0]
    if ($slug -notin $slugs) { throw "Broken wiki link in $($page.Name): $target" }
  }
}
Write-Output "Validated $($pages.Count) Markdown files, including navigation."
if (!$Publish) {
  Write-Output 'Preview only. Pass -Publish to commit these pages to the GitHub wiki.'
  return
}
foreach ($command in 'git', 'gh') {
  if (!(Get-Command $command -ErrorAction SilentlyContinue)) { throw "Missing tool: $command" }
}
function Invoke-WikiGit {
  param([string[]]$Arguments)
  & git -c credential.helper= -c 'credential.helper=!gh auth git-credential' @Arguments
  if ($LASTEXITCODE -ne 0) { throw 'Wiki Git command failed. Authenticate with gh auth login and ensure its first page exists.' }
}

$oldPrompt = $env:GIT_TERMINAL_PROMPT
$oldInteractive = $env:GCM_INTERACTIVE
try {
  $env:GIT_TERMINAL_PROMPT = '0'
  $env:GCM_INTERACTIVE = 'Never'
  if (!(Test-Path -LiteralPath $checkout)) {
    New-Item -ItemType Directory -Force -Path (Split-Path $checkout -Parent) | Out-Null
    Invoke-WikiGit -Arguments @('clone', $remote, $checkout)
  }
  $origin = & git -C $checkout remote get-url origin
  if ($LASTEXITCODE -ne 0 -or $origin -ne $remote) { throw 'build/wiki is not the expected wiki checkout.' }
  $dirty = & git -C $checkout status --porcelain
  if ($LASTEXITCODE -ne 0 -or $dirty) { throw 'Resolve existing changes in build/wiki before publishing.' }
  Invoke-WikiGit -Arguments @('-C', $checkout, 'pull', '--ff-only')
  foreach ($page in $pages) {
    Copy-Item -LiteralPath $page.FullName -Destination (Join-Path $checkout $page.Name) -Force
  }
  $names = @($pages | ForEach-Object Name)
  Invoke-WikiGit -Arguments (@('-C', $checkout, 'add', '--') + $names)
  & git -C $checkout diff --cached --quiet
  if ($LASTEXITCODE -eq 0) { Write-Output "Wiki is already current: $wiki"; return }
  if ($LASTEXITCODE -ne 1) { throw 'Could not inspect staged wiki changes.' }
  $author = & git -C $root config user.name
  $email = & git -C $root config user.email
  if (!$author -or !$email) { throw 'Configure Git user.name and user.email before publishing.' }
  Invoke-WikiGit -Arguments @('-C', $checkout, '-c', "user.name=$author", '-c', "user.email=$email", 'commit', '-m', 'docs: update BettaByte wiki guides')
  Invoke-WikiGit -Arguments @('-C', $checkout, 'push', 'origin', 'HEAD')
  Write-Output "Published wiki: $wiki"
} finally {
  $env:GIT_TERMINAL_PROMPT = $oldPrompt
  $env:GCM_INTERACTIVE = $oldInteractive
}
