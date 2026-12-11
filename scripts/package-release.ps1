[CmdletBinding()]
param([string]$OutputDirectory = 'build/packages')

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
function Invoke-Checked {
  param([string]$Program, [string[]]$Arguments)
  & $Program @Arguments
  if ($LASTEXITCODE -ne 0) { throw "$Program failed with exit code $LASTEXITCODE" }
}

Push-Location $root
$originalPath = $env:PATH
try {
  if ($env:OS -ne 'Windows_NT') { throw 'Windows packages require Windows.' }
  foreach ($command in 'cmake', 'cpack', 'ctest') {
    if (!(Get-Command $command -ErrorAction SilentlyContinue)) { throw "Missing tool: $command" }
  }
  if (!(Get-Command makensis.exe -ErrorAction SilentlyContinue)) {
    $localNsis = Join-Path $root 'build/package-tools/nsis-3.11'
    $installedNsis = Join-Path ${env:ProgramFiles(x86)} 'NSIS'
    foreach ($candidate in $localNsis, $installedNsis) {
      if (Test-Path -LiteralPath (Join-Path $candidate 'makensis.exe')) {
        $env:PATH = "$candidate;$env:PATH"
        break
      }
    }
    if (!(Get-Command makensis.exe -ErrorAction SilentlyContinue)) {
      throw 'Install NSIS and add its makensis.exe directory to PATH before packaging.'
    }
  }

  Invoke-Checked cmake @('--preset', 'release', '-DCMAKE_DISABLE_FIND_PACKAGE_raylib=ON')
  $cache = Get-Content build/release/CMakeCache.txt
  $version = ($cache | Select-String '^CMAKE_PROJECT_VERSION:STATIC=(.+)$').Matches.Groups[1].Value
  if ($version -notmatch '^\d+\.\d+\.\d+$') { throw 'Invalid project version.' }
  $header = Get-Content src/core/version.h -Raw
  if (!$header.Contains('kVersion = "' + $version + '"')) {
    throw 'CMakeLists.txt and src/core/version.h versions differ.'
  }
  Invoke-Checked cmake @('--build', '--preset', 'release', '--parallel')
  Invoke-Checked ctest @('--preset', 'release', '--output-on-failure')

  # A fresh staging directory prevents old packages entering this release's checksums.
  $stage = Join-Path $root ("build/release-staging-" + [guid]::NewGuid())
  Invoke-Checked cpack @('--config', 'build/release/CPackConfig.cmake', '-B', $stage, '-G', 'ZIP')
  Invoke-Checked cpack @('--config', 'build/release/CPackConfig.cmake', '-B', $stage, '-G', 'NSIS')
  & (Join-Path $PSScriptRoot 'package-lively.ps1') -OutputDirectory $stage
  $assets = @(Get-ChildItem -LiteralPath $stage -File | Where-Object Extension -in '.zip', '.exe' | Sort-Object Name)
  if ($assets.Count -ne 3) { throw 'Expected exactly three packages: installer, portable ZIP, Lively ZIP.' }
  $checksums = foreach ($asset in $assets) {
    $hash = Get-FileHash -LiteralPath $asset.FullName -Algorithm SHA256
    "$($hash.Hash.ToLowerInvariant())  $($asset.Name)"
  }
  $checksums | Set-Content -LiteralPath (Join-Path $stage 'SHA256SUMS.txt') -Encoding ASCII
  $output = if ([IO.Path]::IsPathRooted($OutputDirectory)) { $OutputDirectory } else { Join-Path $root $OutputDirectory }
  New-Item -ItemType Directory -Force -Path $output | Out-Null
  foreach ($asset in $assets) { Copy-Item -LiteralPath $asset.FullName -Destination $output -Force }
  Copy-Item -LiteralPath (Join-Path $stage 'SHA256SUMS.txt') -Destination $output -Force
  Write-Output "BettaByte $version packages and checksums: $output"
  Write-Output 'Local packages only. No tag, commit, push, or GitHub release was created.'
} finally {
  $env:PATH = $originalPath
  Pop-Location
}
