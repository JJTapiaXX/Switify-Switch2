# Switify for Nintendo Switch 2

Use Spotify from the Ultrahand overlay while a kaiHEN plugin handles playback in the background. Pair once from Spotify on your phone. No separate Switify NRO is required.

**[Download Switify for Switch 2 · Alpha 2.4](https://github.com/JJTapiaXX/Switify-Switch2/releases/download/s2-alpha-2.4/Switify-Switch2-Alpha2.4.zip)** · [Release notes](https://github.com/JJTapiaXX/Switify-Switch2/releases/tag/s2-alpha-2.4) · [Build from source](switch2/BUILD.md)

This is an unofficial port of [DomazinUS/Switify](https://github.com/DomazinUS/Switify). Alpha 2.4 has worked on a Switch 2 in hardware testing. Compatibility can vary with firmware, games, account eligibility and Spotify service changes. For the original Switch, use [upstream releases](https://github.com/DomazinUS/Switify/releases).

## Before installing

- Start with a Switch 2 already running [kaiHEN 1.0.0 or later](https://github.com/ouncebrew/kaihen/releases/tag/1.0.0). Follow kaiHEN’s instructions for your setup. This ZIP does not install or start kaiHEN.
- Install [Ultrahand 2.7.0](https://github.com/ppkantorski/Ultrahand-Overlay/releases/tag/v2.7.0) using **sdout-ounce.zip**. This Switch 2 package includes [nx-ovlloader 2.1.0](https://github.com/ppkantorski/nx-ovlloader/releases/tag/v2.1.0) and Ultrahand Reload. Confirm the menu opens before adding Switify.
- Use Spotify Premium and a phone with Spotify installed. Put the phone and console on the same trusted Wi-Fi network. Check the console date and time.

## Install or update

1. If Switify is running, open **Switify → Settings → Stop background playback**. Back up existing Switify files privately and power down before removing the SD card.
2. Download **Switify-Switch2-Alpha2.4.zip** from the link above. GitHub’s automatic source archives are for developers.
3. Extract the contents directly to the SD card root. Merge the three folders. Check the paths below, including the leading dot in **.overlays**. Keep the empty **manual.flag** file so the plugin starts on demand.
4. Start kaiHEN, open Ultrahand with your configured shortcut (by default, hold **C** for half a second), then select **Switify**. The overlay starts the plugin.

~~~text
SD card root
├── config/Switify/ounce-ca.pem
├── kaihen/plugins/Switify/Switify.nso
├── kaihen/plugins/Switify/flags/manual.flag
└── switch/.overlays/Switify.ovl
~~~

## Pair and play

1. On your phone, open Spotify and tap the device picker on the Now Playing screen.
2. Choose **Switify S2**. If you see an older device called Switify, choose the one ending in **S2**. Users upgrading from earlier alphas need to pair once with this new device.
3. Wait for **Online**, then open Home or Library and start a track. Close the overlay to leave playback running. Reopen it for controls, or use **Stop background playback** in Settings to end the service.

The overlay still displays **v0.6.0 S2-a2**. Alpha 2.4 updates the background plugin. To verify it loaded, look for **S2 a2.4 clock** in `config/Switify/background.log`.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| Ultrahand will not open | Check `kaihen/plugins/nx-ovlloader/nx-ovlloader.nso` and `switch/.overlays/ovlmenu.ovl`. Run Ultrahand Reload from the homebrew menu. |
| Dormant or Starting | Check the plugin path and `kaihen/plugin-status.txt`. In Switify Settings, try **Retry automatic startup** and **Refresh connection**. |
| Phone cannot see Switify S2 | Open the overlay first. Allow Spotify local network access. Avoid guest Wi-Fi or networks that isolate devices. A saved login may skip discovery. |
| TLS error or clock warning | Correct the console date and time, confirm the PEM file is present, then restart the plugin. |
| Online but Login5 rejects the session | Confirm the Alpha 2.4 plugin is running. To reset pairing, stop the plugin and privately rename `config/Switify/credentials-s2-v2.json` to a backup, then restart and pair with **Switify S2** once. If it repeats, record the error instead of repeatedly signing in. |

**Privacy:** The SD card stores a reusable Spotify login. Never share credentials files, tokens, cookies, a complete config directory or unredacted logs. When reporting a problem, include the versions, last successful step and exact error. The new plugin leaves older `credentials.json` files alone.

**Uninstall:** Stop the service and power down. Remove the four files listed above. To remove the saved login too, remove the private Switify credentials you no longer need. Leave other plugins and shared loader files in place.

## Credits and licensing

Original application by HiroshiYamauchi and the [Switify contributors](https://github.com/DomazinUS/Switify/graphs/contributors). Switch 2 fork maintained by [JJTapiaXX](https://github.com/JJTapiaXX). Thanks to the kaiHEN, ounce-devkit, libultrahand, cspot and Bell projects. The [go-librespot discovery fix](https://github.com/devgianlu/go-librespot/commit/5555603) informed the new phone pairing flow.

The engine is GPL-3.0-or-later and the separately built overlay is GPL-2.0-only. See [LICENSE](LICENSE), [LICENSES](LICENSES), [third-party notices](THIRD_PARTY_NOTICES.md), [libkaihen license](switch2/libkaihen/LICENSE) and [upstream documentation](README.upstream.md). This project is independent of Spotify and Nintendo.
