# One-time Windows dev environment setup for ace-render
$ErrorActionPreference = "Stop"

$VcpkgRoot = if ($env:VCPKG_ROOT) { $env:VCPKG_ROOT } else { "C:\dev\vcpkg" }

if (-not (Test-Path "$VcpkgRoot\vcpkg.exe")) {
    Write-Host "Cloning vcpkg to $VcpkgRoot ..."
    New-Item -ItemType Directory -Force -Path (Split-Path $VcpkgRoot) | Out-Null
    git clone https://github.com/microsoft/vcpkg.git $VcpkgRoot
    & "$VcpkgRoot\bootstrap-vcpkg.bat"
}

Write-Host "Installing manifest dependencies (Catch2, OpenEXR) ..."
& "$VcpkgRoot\vcpkg.exe" install --triplet x64-windows

$TevDir = "$env:LOCALAPPDATA\ace-render\tools"
New-Item -ItemType Directory -Force -Path $TevDir | Out-Null
$TevExe = "$TevDir\tev.exe"
if (-not (Test-Path $TevExe)) {
    Write-Host "Download tev from https://github.com/Tom94/tev/releases and place tev.exe at:"
    Write-Host "  $TevExe"
}

Write-Host "Done. Set VCPKG_ROOT=$VcpkgRoot if not already set."
