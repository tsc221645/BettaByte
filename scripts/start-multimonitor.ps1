param([string]$Executable)
$ErrorActionPreference = 'Stop'
if (!$Executable) {
  $Executable = Join-Path $PSScriptRoot 'bettabyte.exe'
  if (!(Test-Path -LiteralPath $Executable)) {
    $Executable = Join-Path (Split-Path $PSScriptRoot -Parent) 'build/release/bettabyte.exe'
  }
}
$Executable = (Resolve-Path -LiteralPath $Executable).Path
Add-Type -AssemblyName System.Windows.Forms
$count = [System.Windows.Forms.Screen]::AllScreens.Count
for ($index = 1; $index -le $count; $index++) {
  # Raylib enumerates the monitors; use indices only, not WinForms ordering/coordinates.
  Start-Process -FilePath $Executable -ArgumentList @('--monitor', "$index", '--profile', "monitor-$index", '--seed', "$(1337 + $index)")
}
Write-Output "Started $count independent aquariums. Save settings separately in each window."
