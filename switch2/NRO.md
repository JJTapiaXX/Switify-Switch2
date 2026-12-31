# Switify for Switch 2 · Standalone NRO v1.0.0

[Download the NRO ZIP](https://github.com/JJTapiaXX/Switify-Switch2/releases/download/v1.0.0/Switify-Switch2-NRO-v1.0.0.zip) · [Both Switch 2 packages](../README.md#downloads)

ZIP SHA-256 `168a8ea20c18aca3ae4e85b7f023f0c3d2b5af7b633e310cc568c0639b4504ef`

## Install and sign in

1. Start with a working Switch 2 homebrew launcher capable of running NRO files. Use Spotify Premium, set the console clock correctly and connect the console and phone to the same trusted Wi-Fi.
2. If you use the Switify overlay, select **Settings → Stop background playback** first. The two clients share a saved login. Run one at a time. Back up your existing Switify files privately and power down before removing the SD card.
3. Extract **Switify-Switch2-NRO-v1.0.0.zip** to the SD root. Check for **switch/Switify/Switify.nro**. This adds one app. It includes no launcher, overlay or plugin.
4. Launch **Switify S2** from the homebrew menu. Prefer full application mode if available. If your existing session loads, skip pairing. Otherwise play something in Spotify on the phone, open the device picker and select **Switify S2**.
5. Wait for the account to load. Try a track from Home. Exit the NRO before starting the background plugin again. Use the overlay package for playback during games.

## Troubleshooting

- **Device missing from Spotify** — Allow local network access on your phone and avoid guest Wi-Fi. A saved login can skip discovery.
- **Unexpected return to the homebrew menu** — Check that you installed the NRO from this release and stopped the background plugin. If a crash follows, reboot before opening the menu again. Check `config/Switify/startup.log`, `app.log` and `graphics.log` in the same directory. Graphics errors can be from earlier launches.
- **Reporting an issue** — Include firmware, launcher, launch mode, last successful step and exact error. Never share the full config folder, credentials, tokens or unredacted logs.
- **Uninstall** — Remove only `switch/Switify/Switify.nro` to keep your saved session and overlay.

## Build from source

Use the Windows prerequisites in [BUILD.md](BUILD.md) plus the SDK Switch 2 EGL and GLES portlibs. From the root in PowerShell 7.3 or newer run

    ./switch2/build-nro.ps1 -Sdk C:/sdk/ounce-sdk -Ninja C:/tools/ninja.exe

Find the ZIP under switch2/out/nro/stage-*/. This source snapshot targets Switch 2. Use upstream for the original Switch and desktop builds.
