[CmdletBinding()]
param(
  [ValidateSet('debug', 'release')][string]$Configuration = 'debug',
  [switch]$SkipBuild
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$gallery = Join-Path $projectRoot 'build/gallery-staging'
$publishedGallery = Join-Path $projectRoot 'docs/gallery'
$executable = Join-Path $projectRoot "build/$Configuration/bettabyte.exe"
if ($env:OS -ne 'Windows_NT') { $executable = Join-Path $projectRoot "build/$Configuration/bettabyte" }

function Invoke-Native {
  param([string]$Program, [string[]]$Arguments)
  & $Program @Arguments
  if ($LASTEXITCODE -ne 0) { throw "$Program failed with exit code $LASTEXITCODE" }
}

Push-Location $projectRoot
try {
  if (-not $SkipBuild) {
    Invoke-Native -Program cmake -Arguments @('--preset', $Configuration, '-DBETTABYTE_GRAPHICS_TESTS=ON')
    Invoke-Native -Program cmake -Arguments @('--build', '--preset', $Configuration, '--parallel')
  }
  if (-not (Test-Path -LiteralPath $executable)) { throw 'Build the application first.' }
  $renderTest = Join-Path $projectRoot "build/$Configuration/bettabyte_render_tests.exe"
  if ($env:OS -ne 'Windows_NT') { $renderTest = Join-Path $projectRoot "build/$Configuration/bettabyte_render_tests" }
  if (-not (Test-Path -LiteralPath $renderTest)) {
    throw 'Configure BETTABYTE_GRAPHICS_TESTS=ON and build before using -SkipBuild.'
  }
  Invoke-Native -Program ctest -Arguments @('--preset', $Configuration, '--output-on-failure', '--timeout', '60')
  New-Item -ItemType Directory -Force -Path $gallery | Out-Null
  $revision = (& git rev-parse HEAD).Trim()
  if ($LASTEXITCODE -ne 0) { throw 'Cannot determine the source revision.' }
  $dirty = [bool](& git status --porcelain --untracked-files=no)
  $captures = @(
    @{ file = 'spanning.png'; preset = 'plants/showcase'; seconds = 40; settings = $false; span = $true },
    @{ file = 'aquarium.png'; preset = 'colors/butterfly'; seconds = 12; settings = $false },
    @{ file = 'swimming-24s.png'; preset = 'colors/butterfly'; seconds = 24; settings = $false },
    @{ file = 'swimming-40s.png'; preset = 'colors/butterfly'; seconds = 40; settings = $false },
    @{ file = 'settings.png'; preset = 'varieties/crowntail'; seconds = 12; settings = $true },
    @{ file = 'clock-terminal.png'; preset = 'clocks/terminal'; seconds = 24; settings = $false },
    @{ file = 'clock-pixel.png'; preset = 'clocks/pixel'; seconds = 40; settings = $false },
    @{ file = 'planted-aquarium.png'; preset = 'plants/showcase'; seconds = 24; settings = $false },
    @{ file = 'mystery.png'; preset = 'mystery'; seconds = 12; settings = $false }
  )
  $entries = @()
  # Capture presets, not the owner's private settings; this path is never saved.
  $unusedSettings = Join-Path $projectRoot 'build/gallery-user-settings.json'
  foreach ($capture in $captures) {
    $destination = Join-Path $gallery $capture.file
    $captureArgs = @('--config', $unusedSettings, '--preset', $capture.preset,
      '--seed', '1337', '--capture', $destination, '--capture-at', [string]$capture.seconds)
    if ($capture.settings) { $captureArgs += '--capture-settings' }
    if ($capture.span) { $captureArgs += '--span' }
    Invoke-Native -Program $executable -Arguments $captureArgs
    $entries += [ordered]@{
      file = $capture.file; kind = 'application'; preset = $capture.preset;
      seed = 1337; simulated_seconds = $capture.seconds; settings_panel = $capture.settings;
      span_monitors = [bool]$capture.span;
      sha256 = (Get-FileHash -LiteralPath $destination -Algorithm SHA256).Hash.ToLowerInvariant()
    }
  }
  $comparisons = @(
    @{ file = 'monitors.png'; source = "build/$Configuration/monitor-settings-preview.png"; kind = 'native Display panel with monitor selection and independent aquarium launcher' },
    @{ file = 'varieties.png'; source = 'betta-varieties-preview.png'; kind = 'rendered variety comparison' },
    @{ file = 'colors.png'; source = 'betta-colors-preview.png'; kind = 'rendered pigment comparison' },
    @{ file = 'clocks.png'; source = "build/$Configuration/clock-styles-preview.png"; kind = 'six rendered clock styles at 22:08:35 on 2026-12-10' },
    @{ file = 'plants.png'; source = 'water-plants-preview.png'; kind = 'eight original procedural plant forms rendered through ASCII' },
    @{ file = 'rolls.png'; source = 'betta-rolls-preview.png'; kind = 'four fixed longitudinal roll poses rendered through ASCII' }
  )
  foreach ($comparison in $comparisons) {
    $source = Join-Path $projectRoot $comparison.source
    if (-not (Test-Path -LiteralPath $source)) { throw "Missing rendered comparison: $source" }
    $destination = Join-Path $gallery $comparison.file
    Copy-Item -LiteralPath $source -Destination $destination
    $entries += [ordered]@{
      file = $comparison.file; kind = $comparison.kind;
      sha256 = (Get-FileHash -LiteralPath $destination -Algorithm SHA256).Hash.ToLowerInvariant()
    }
  }
  $manifest = [ordered]@{
    captured_at_utc = [DateTime]::UtcNow.ToString('o'); source_revision = $revision;
    source_has_uncommitted_changes = $dirty; configuration = $Configuration;
    note = 'Actual native application/test renders. Clock in application shots uses local wall time. No desktop screenshot or reference photograph is included.';
    captures = $entries
  }
  $manifest | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath (Join-Path $gallery 'captures.json') -Encoding UTF8
  New-Item -ItemType Directory -Force -Path $publishedGallery | Out-Null
  foreach ($entry in $entries) {
    Copy-Item -LiteralPath (Join-Path $gallery $entry.file) -Destination (Join-Path $publishedGallery $entry.file)
  }
  Copy-Item -LiteralPath (Join-Path $gallery 'captures.json') -Destination (Join-Path $publishedGallery 'captures.json')
  Write-Output "Updated curated gallery: $publishedGallery"
  Write-Output 'Review the PNGs and captures.json before including them in a commit. No commit or push was made.'
} finally {
  Pop-Location
}
