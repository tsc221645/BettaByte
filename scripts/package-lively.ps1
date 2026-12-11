param(
  [ValidateSet('debug', 'release')][string]$Configuration = 'release',
  [string]$OutputDirectory = 'build/packages'
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$build = Join-Path $root "build/$Configuration"
$cache = Get-Content (Join-Path $build 'CMakeCache.txt')
$version = ($cache | Select-String '^CMAKE_PROJECT_VERSION:STATIC=(.+)$').Matches.Groups[1].Value
if ($version -notmatch '^\d+\.\d+\.\d+$') { throw 'Configure the build before packaging.' }
$stage = Join-Path $root ("build/lively-stage-" + [guid]::NewGuid())
cmake --install $build --prefix $stage --component Runtime
if ($LASTEXITCODE -ne 0) { throw 'Runtime installation failed.' }
foreach ($file in 'bettabyte.exe', 'LivelyInfo.json', 'Bettabyte.png') {
  if (!(Test-Path (Join-Path $stage $file))) { throw "Missing wallpaper asset: $file" }
}
$output = if ([IO.Path]::IsPathRooted($OutputDirectory)) { $OutputDirectory } else { Join-Path $root $OutputDirectory }
New-Item -ItemType Directory -Force $output | Out-Null
$archive = Join-Path $output "BettaByte-$version-Lively.zip"
Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $archive -Force
Write-Output "Lively wallpaper: $archive"
