# Build the Switch 2 port

This branch targets the Switch 2 plugin and overlay. The original Switch scripts and BUILDING.md describe upstream targets. Use the following workflow for this fork.

## Windows environment

- PowerShell 7.3 or newer, native CMake (tested with 4.4), Ninja 1.12.1 and a short checkout path.
- [ounce-devkit](https://github.com/ouncebrew/ounce-devkit) 20261117 with Windows devkitA64 16.1.0, libounce, kaiHEN portlibs and the native packaging tools. The SDK root contains devkitA64, libounce, portlibs and tools.
- devkitPro Switch portlibs for curl, zlib and mbedTLS in `C:\devkitPro\portlibs\switch`. The build links against libounce.
- Place ninja.exe in switch2 or pass its path using -Ninja. Use -CMake to override the default installation path.

From the checkout root, run the following with your own SDK location.

~~~powershell
./switch2/build.ps1 -Sdk C:/sdk/ounce-sdk -Ninja C:/tools/ninja.exe
~~~

The script checks the SHA-256 of the libultrahand 2.7.0 download, builds both AArch64 programs and prints the path to a fresh SD-root ZIP under switch2/out. Keep out/Switify.elf and out/bg/switify-background privately for crash symbolication. Never package your SD card contents or local logs.

For host tests, install Visual Studio 2022 Community with desktop C++ tools. Run from the switch2 directory.

~~~powershell
./tests.cmd
./welcome.cmd
./pairing-test.cmd
~~~

These test service state, synthetic account responses and discovery metadata. On hardware, test startup, phone pairing, browsing, playback, overlay reopen, plugin shutdown and saved login after a restart.

## Port details

Based on [Switify 12f42b2](https://github.com/DomazinUS/Switify/commit/12f42b2cfff227c80088a12dcee4e6c2bd484c4e). The plugin uses a private [libkaihen snapshot](https://github.com/ouncebrew/kaihen/tree/06cebd58840ec691919f2cd509a69a965ee418e6/libkaihen) with the scalar message limit raised to 216 bytes for Switify IPC. It initializes the console clock before TLS, advertises the same client ID for discovery and Login5 and uses a separate Switch 2 credentials file. The overlay uses [libultrahand 2.7.0](https://github.com/ppkantorski/libultrahand/releases/tag/v2.7.0) and the bundled stb_image JPEG decoder.

The embedded [Mozilla CA bundle distributed by curl](https://curl.se/docs/caextract.html) is also extracted for artwork requests. Keep the root bundle up to date and preserve certificate verification. The published archive combines the hardware-tested Alpha 2 overlay with the Alpha 2.4 plugin.
