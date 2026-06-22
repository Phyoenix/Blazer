param(
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Debug",
    [switch]$Gpu
)

$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root

function Find-CMake {
    if (Get-Command cmake -ErrorAction SilentlyContinue) { return "cmake" }
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        $vs = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -property installationPath
        $candidate = Join-Path $vs "Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
        if (Test-Path $candidate) { return $candidate }
    }
    throw "cmake not found. Install Visual Studio 2022+ with C++ CMake tools."
}

$cmake = Find-CMake
$buildDir = Join-Path $Root "build"
$toolchain = $null
if ($env:VCPKG_ROOT -and (Test-Path "$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake")) {
    $toolchain = "$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake"
} elseif (Test-Path "C:\dev\vcpkg\scripts\buildsystems\vcpkg.cmake") {
    $toolchain = "C:\dev\vcpkg\scripts\buildsystems\vcpkg.cmake"
}

$args = @("-B", $buildDir, "-DCMAKE_BUILD_TYPE=$Config")
if ($toolchain) { $args += @("-DCMAKE_TOOLCHAIN_FILE=$toolchain") }
if ($Gpu) { $args += @("-DACE_RENDER_GPU=ON") }

& $cmake @args
& $cmake --build $buildDir --config $Config --parallel

Write-Host "Build complete: $buildDir\$Config\pbrt.exe"
