#requires -Version 7.3
param(
    [Parameter(Mandatory)][string]$Sdk,
    [string]$Ninja = "$PSScriptRoot/ninja.exe",
    [string]$CMake = "C:/Program Files/CMake/bin/cmake.exe"
)
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
Set-Location $PSScriptRoot
$env:DEVKITPRO = (Resolve-Path $Sdk).Path.Replace("\","/")
$Sdk = $env:DEVKITPRO
$Ninja = (Resolve-Path $Ninja).Path.Replace("\","/")
$port = "C:/devkitPro/portlibs/switch"
$bin = "$Sdk/devkitA64/bin/aarch64-none-elf"
$u = "deps/libultrahand-2.7.0"
$k = "$Sdk/portlibs/switch2"
$p = "../phase2"
New-Item -ItemType Directory -Force deps,out,out/obj | Out-Null
if (!(Test-Path deps/ultra.zip)) {
    Invoke-WebRequest https://codeload.github.com/ppkantorski/libultrahand/zip/refs/tags/v2.7.0 -OutFile deps/ultra.zip
}
if ((Get-FileHash deps/ultra.zip).Hash -ne '97AB690BB33E06120AE3003B97090397D15AACAEDAD261AD643A68F81C5653D0') {
    throw 'Unexpected libultrahand archive. Check the tag and download.'
}
[IO.Compression.ZipFile]::ExtractToDirectory("$PWD/deps/ultra.zip","$PWD/deps",$true)
& $CMake -S "$p/sysmodule" -B out/bg -G Ninja "-DCMAKE_MAKE_PROGRAM=$Ninja" "-DCMAKE_TOOLCHAIN_FILE=$PWD/ounce.cmake" "-DCMAKE_POLICY_VERSION_MINIMUM=3.13" "-DCMAKE_PREFIX_PATH=$port" -DCMAKE_BUILD_TYPE=MinSizeRel
& $Ninja -C out/bg -j4

$arch = "-mcpu=cortex-a78c+crypto -mtp=soft -fPIE".Split()
$header = [IO.File]::ReadAllText("$PWD/$u/libtesla/include/tesla.hpp")
$marker = '// Directional key release tracking'
if ($header.IndexOf($marker) -lt 0) { throw 'Unexpected input handler' }
$header = $header.Replace($marker, "
            // Retain a single sampled direction released before this frame.
            const u64 tapMask = KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT;
            const u64 tap = keysDown & tapMask;
            if (!handled && !touchDetected && !keysHeld && tap && !(keysDown & ~tapMask) &&
                ((!!(tap & KEY_UP)) + (!!(tap & KEY_DOWN)) +
                 (!!(tap & KEY_LEFT)) + (!!(tap & KEY_RIGHT)) == 1))
                keysHeld = tap;
")
$header = $header.Replace("waiterForUEvent(&eventPollerStopEvent), 16'000'000ULL", "waiterForUEvent(&eventPollerStopEvent), shData->overlayOpen.load() ? 8'000'000ULL : 16'000'000ULL")
New-Item -ItemType Directory -Force -Path out/input | Out-Null
[IO.File]::WriteAllText("$PWD/out/input/tesla.hpp", $header)
$inc=@("out/input","libkaihen/include","$u/common","$u/libtesla/include","$u/libultra/include","$p/common/include","$p/ipc-client/include","$Sdk/libounce/include","$k/include","$port/include") | ForEach-Object {"-I$_"}
$flags = "-Os -ffunction-sections -fdata-sections -fno-strict-aliasing -D__SWITCH__ -D__SWITCH2__ -DNDEBUG=1 -DULTRAHAND_OUNCE_BACKEND=1".Split()
$objects = @()
foreach ($file in Get-ChildItem "$p/overlay/source/*","$p/ipc-client/source/*","$u/common/*","$u/libtesla/source/*","$u/libultra/source/*" -Include *.cpp,*.c) {
    $o = "out/obj/$($file.Name).o"
    $objects += $o
    $cc = "gcc"
    $cpp = @()
    if ($file.Extension -eq ".cpp") {
        $cc = "g++"
        $cpp = "-std=gnu++26 -fno-rtti -fno-exceptions".Split()
    }
    & "$bin-$cc.exe" @arch @inc @flags @cpp -c $file.FullName -o $o
}
& "$bin-g++.exe" @arch "-specs=$Sdk/libounce/switch.specs" @objects "-L$Sdk/libounce/lib" "-L$k/lib" "-L$port/lib" -o out/Switify.elf "-Wl,--gc-sections" -lkaihen -lcurl -lz -lmbedtls -lmbedx509 -lmbedcrypto -lounce_core -lm

$sd = "$PWD/out/sd-$([guid]::NewGuid())"
$plugin = "$sd/kaihen/plugins/Switify"
$overlay = "$sd/switch/.overlays/Switify.ovl"
New-Item -ItemType Directory -Force "$plugin/flags","$sd/switch/.overlays","$sd/config/Switify" | Out-Null
[IO.File]::WriteAllBytes("$plugin/flags/manual.flag",[byte[]]@())
$roots = [IO.File]::ReadAllText("$PWD/../vendor/cspot/bell/main/io/ounce_roots.inc").Replace("`r`n","`n")
if (!$roots.StartsWith('R"ROOTS(') -or !$roots.EndsWith(')ROOTS"')) {throw 'Invalid root bundle'}
[IO.File]::WriteAllText("$sd/config/Switify/ounce-ca.pem",$roots.Substring(8,$roots.Length-15))
& "$Sdk/tools/bin/elf2nso.exe" out/bg/switify-background "$plugin/Switify.nso"
& "$Sdk/tools/bin/nacptool.exe" --create Switify "Switify contributors" "1.0.1" out/Switify.nacp
& "$Sdk/tools/bin/elf2nro.exe" out/Switify.elf $overlay --nacp=out/Switify.nacp
$x = [IO.File]::OpenWrite($overlay)
try {
    $x.Position = $x.Length
    $x.Write([Text.Encoding]::ASCII.GetBytes("ULTR2"),0,5)
} finally { $x.Dispose() }
[IO.Compression.ZipFile]::CreateFromDirectory($sd,"$sd.zip")
Write-Output "Install archive $sd.zip"
