#requires -Version 7.3
param([Parameter(Mandatory)][string]$Sdk,
      [string]$Ninja="ninja.exe", [string]$CMake="C:/Program Files/CMake/bin/cmake.exe",
      [string]$BuildDir="$PSScriptRoot/out/nro")
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$true
$Sdk=(Resolve-Path $Sdk).Path
$env:DEVKITPRO=$Sdk.Replace("\","/")
$Ninja=(Get-Command $Ninja).Source
$BuildDir=[IO.Path]::GetFullPath($BuildDir,$PWD.Path)
$root=(Resolve-Path "$PSScriptRoot/..").Path
& $CMake -S "$root/app" -B $BuildDir -G Ninja "-DCMAKE_MAKE_PROGRAM=$Ninja" "-DCMAKE_TOOLCHAIN_FILE=$PSScriptRoot/ounce.cmake" "-DCMAKE_POLICY_VERSION_MINIMUM=3.13" "-DCMAKE_PREFIX_PATH=C:/devkitPro/portlibs/switch" -DCMAKE_BUILD_TYPE=MinSizeRel
& $Ninja -C $BuildDir -j5
# A Switch 1 Mesa build can link successfully but fail at eglInitialize.
$map = "$BuildDir/Switify.map"
if (!(Select-String -LiteralPath $map -SimpleMatch 'libouncevk-gl.a(' -Quiet) -or
    (Select-String -LiteralPath $map -Pattern 'portlibs[/\\]switch[/\\]lib[/\\]lib(EGL|GLESv2|glapi|drm_nouveau)\.a' -Quiet)) {
    throw 'Unexpected graphics libraries in Switify.map. Check the SDK and link order.'
}
$stage="$BuildDir/stage-$([guid]::NewGuid())"
$romfs="$stage/romfs"
$sd="$stage/sd"
$dest="$sd/switch/Switify"
New-Item -ItemType Directory -Path $dest,$romfs -Force | Out-Null
Get-ChildItem "$root/app/resources" | Where-Object Name -ne 'font' | Copy-Item -Destination $romfs -Recurse
& "$Sdk/tools/bin/nacptool.exe" --create "Switify S2" "HiroshiYamauchi" "0.8.0-S2a5" "$stage/Switify.nacp"
& "$Sdk/tools/bin/elf2nro.exe" "$BuildDir/Switify" "$dest/Switify.nro" "--icon=$root/app/resources/icon/icon.jpg" "--nacp=$stage/Switify.nacp" "--romfsdir=$romfs"
[IO.Compression.ZipFile]::CreateFromDirectory($sd,"$stage/Switify-S2-NRO-0.8.0-alpha5.zip")
Get-FileHash "$stage/*.zip"
