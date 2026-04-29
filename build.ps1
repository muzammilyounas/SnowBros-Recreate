# Snow Bros — primary build script for Windows + MSYS2 UCRT64.
# Compiles all .cpp under src/ into a single executable using the MSYS2 g++
# and SFML 3. Run from PowerShell:  .\build.ps1
#
# Other paths: build.sh (MSYS2 bash), Makefile, CMakeLists.txt.

param(
    [string]$CXX  = "C:\msys64\ucrt64\bin\g++.exe",
    [string]$Out  = "SnowBros.exe",
    [switch]$Clean
)

$ErrorActionPreference = "Stop"
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $ScriptDir

if ($Clean) {
    Remove-Item -Force -ErrorAction SilentlyContinue $Out
    Get-ChildItem -Recurse -Path src -Filter *.o | Remove-Item -Force
    Write-Output "Cleaned."
    return
}

if (-not (Test-Path $CXX)) {
    Write-Error "g++ not found at $CXX. Install MSYS2 UCRT64 with mingw-w64-ucrt-x86_64-gcc and mingw-w64-ucrt-x86_64-sfml, or set the -CXX parameter."
}

$sources = Get-ChildItem -Recurse -Path src -Filter *.cpp | ForEach-Object { $_.FullName }
if ($sources.Count -eq 0) {
    Write-Error "No source files found under src\."
}

$cxxFlags = @(
    "-std=c++17",
    "-Wall", "-Wextra", "-Wpedantic", "-Wno-unused-parameter",
    "-O2",
    "-Isrc"
)

$ldFlags = @(
    "-lsfml-graphics",
    "-lsfml-window",
    "-lsfml-audio",
    "-lsfml-system"
)

Write-Output ("Compiling {0} source files..." -f $sources.Count)
$gccArgs = $cxxFlags + $sources + @("-o", $Out) + $ldFlags

# PowerShell promotes any line g++ writes to stderr into a NativeCommandError
# even when exit code is 0 (e.g. -Wpedantic warnings). Redirect stderr to a
# log file and surface it ourselves.
$ErrorActionPreference = "Continue"
& $CXX @gccArgs 2> build.err
$exit = $LASTEXITCODE
$ErrorActionPreference = "Stop"

if (Test-Path build.err) {
    $errText = (Get-Content build.err -Raw)
    if ($errText -and $errText.Trim().Length -gt 0) {
        Write-Output "--- compiler output ---"
        Write-Output $errText
    }
}

if ($exit -ne 0) {
    Write-Error ("Build failed (exit {0}). See build.err." -f $exit)
}

if (Test-Path $Out) {
    $size = (Get-Item $Out).Length
    Write-Output ("Built: {0} ({1:N0} bytes)" -f $Out, $size)
} else {
    Write-Error "Build reported success but no executable was produced."
}
