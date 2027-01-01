param(
    [string]$Ndk = $env:ANDROID_NDK_HOME,
    [string]$CMake = 'cmake',
    [string]$Ninja = 'ninja',
    [string]$BuildDir = (Join-Path $PSScriptRoot 'build'),
    [int]$Number = $env:GITHUB_RUN_NUMBER,
    [int]$Fix = 0
)

$ErrorActionPreference = 'Stop'

if (-not $Ndk) {
    $sdks = @($env:ANDROID_HOME, $env:ANDROID_SDK_ROOT)
    if ($env:LOCALAPPDATA) { $sdks += Join-Path $env:LOCALAPPDATA 'Android\Sdk' }
    foreach ($sdk in $sdks) {
        if (-not $sdk) { continue }
        $found = Get-ChildItem (Join-Path $sdk 'ndk') -Directory -Filter '27.*' -ErrorAction SilentlyContinue | Sort-Object Name | Select-Object -Last 1
        if ($found) { $Ndk = $found.FullName; break }
    }
}
if (-not $Ndk -or -not (Test-Path (Join-Path $Ndk 'build/cmake/android.toolchain.cmake'))) {
    throw 'Android NDK 27 was not found. Set ANDROID_NDK_HOME or pass -Ndk with its folder.'
}
$CMake = (Get-Command $CMake).Source
$Ninja = (Get-Command $Ninja).Source
$onWindows = -not (Get-Variable -Name IsWindows -ErrorAction SilentlyContinue) -or $IsWindows
$hostTag = if ($onWindows) { 'windows-x86_64' } else { 'linux-x86_64' }
$toolchain = Join-Path $Ndk 'build/cmake/android.toolchain.cmake'
$strip = Join-Path $Ndk "toolchains/llvm/prebuilt/$hostTag/bin/llvm-strip"
if ($onWindows) { $strip = "$strip.exe" }

& $CMake -S $PSScriptRoot -B $BuildDir -G Ninja "-DCMAKE_MAKE_PROGRAM=$Ninja" "-DCMAKE_TOOLCHAIN_FILE=$toolchain" '-DANDROID_ABI=arm64-v8a' '-DANDROID_PLATFORM=android-27' '-DANDROID_STL=c++_static' '-DCMAKE_BUILD_TYPE=Release' "-DSILLY_BUILD=$Number" "-DSILLY_FIX=$Fix"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& $CMake --build $BuildDir --target SillyAC
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $strip --strip-unneeded -o (Join-Path $PSScriptRoot 'libSillyAC.so') (Join-Path $BuildDir 'libSillyAC.so')
exit $LASTEXITCODE
