<p align="center">
  <img src="app/resources/icon/icon.jpg" alt="Switify" width="160" height="160">
</p>

<h1 align="center">Switify for Nintendo Switch 2 · v1.0.1</h1>

<table>
  <tr>
    <th width="50%">Ultrahand overlay in-game</th>
    <th width="50%">Full-screen NRO</th>
  </tr>
  <tr>
    <td><a href="images/switch2/ultrahand-overlay.png"><img src="images/switch2/ultrahand-overlay.png" width="440" alt="Switify playback controls and album art beside a running game"></a></td>
    <td><a href="images/switch2/nro-now-playing.png"><img src="images/switch2/nro-now-playing.png" width="440" alt="Switify Now Playing with album art, synced lyrics and playback controls"></a></td>
  </tr>
</table>

Browse Spotify in a full-screen app or control background playback from Ultrahand while you play. This unofficial Switch 2 port is based on [DomazinUS/Switify](https://github.com/DomazinUS/Switify). For the original Switch, use the [upstream releases](https://github.com/DomazinUS/Switify/releases).

## Downloads

[**Download both apps in one ZIP**](https://github.com/JJTapiaXX/Switify-Switch2/releases/download/v1.0.1/Switify-Switch2-Bundle-v1.0.1.zip) · Extract to the SD card root after installing the overlay requirements below. The bundle includes the v1.0.1 overlay, its background plugin and the v1.0.1 NRO. Separate downloads are also available.

| Choose your setup | Download | Setup |
|---|---|---|
| Full-screen app | [**Switify NRO v1.0.1**](https://github.com/JJTapiaXX/Switify-Switch2/releases/download/v1.0.1/Switify-Switch2-NRO-v1.0.1.zip) | [Install the standalone app](#install-the-standalone-app) |
| Background playback during games | [**Switify Overlay v1.0.1**](https://github.com/JJTapiaXX/Switify-Switch2/releases/download/v1.0.1/Switify-Switch2-Overlay-v1.0.1.zip) | [Install the overlay](#install-the-overlay) |

If you already installed the v1.0.1 overlay, you only need the standalone NRO ZIP for the corrected Now Playing controls. Close the app before replacing `switch/Switify/Switify.nro`.

**Run one at a time.** Both clients use the same saved Spotify login. Stop background playback before launching the NRO and exit the NRO before starting the overlay. Either package works independently.

## Features

### Full-screen NRO

- Browse Home, search for artists and podcasts, or open playlists and liked songs in Library.
- Press **+** for the full player with album art, playback controls and synchronized lyrics where available.
- Manage the queue, seek, shuffle, repeat and adjust EQ and streaming quality.

### Ultrahand overlay

Open Switify from HOME or during a game to start the service automatically. The plugin downloads missing cover art in the background. Playlist rows load in small batches, and the overlay handles quick directional taps while you browse.

Control playback during games through Ultrahand. The kaiHEN plugin keeps playing when you close the overlay. [Release notes and checksums](https://github.com/JJTapiaXX/Switify-Switch2/releases/tag/v1.0.1)

## Install the standalone app

1. Start with a working Switch 2 homebrew menu and Spotify Premium. If the overlay is running, choose **Switify → Settings → Stop background playback**. Power down before removing the SD card.
2. Extract **Switify-Switch2-NRO-v1.0.1.zip** to the SD card root. The only file it installs is `switch/Switify/Switify.nro`. Replace the old NRO when updating.
3. Launch **Switify S2** from the homebrew menu. The standalone app requires neither Ultrahand nor the Switify plugin.

### First login

If your library loads, your saved session is active. Otherwise, connect the phone and console to the same Wi-Fi network, check the console clock and play a track in Spotify on the phone. Open the device picker and select **Switify S2**. Once connected, try a track from Home.

[Standalone troubleshooting, checksum and build instructions](switch2/NRO.md)

## Install the overlay

### Requirements

- Start with a Switch 2 already running [kaiHEN 1.0.0 or later](https://github.com/ouncebrew/kaihen/releases/tag/1.0.0). Follow kaiHEN’s instructions for your setup. This ZIP does not install or start kaiHEN.
- Install [Ultrahand 2.7.0](https://github.com/ppkantorski/Ultrahand-Overlay/releases/tag/v2.7.0) using **sdout-ounce.zip**. This Switch 2 package includes [nx-ovlloader 2.1.0](https://github.com/ppkantorski/nx-ovlloader/releases/tag/v2.1.0) and Ultrahand Reload. Confirm the menu opens before adding Switify.
- Use Spotify Premium and a phone with Spotify installed. Put the phone and console on the same trusted Wi-Fi network. Check the console date and time.

### Install or update

1. If Switify is running, open **Switify → Settings → Stop background playback**. Back up existing Switify files privately and power down before removing the SD card.
2. Download **Switify-Switch2-Overlay-v1.0.1.zip** from the link above. GitHub’s automatic source archives are for developers.
3. Extract the contents directly to the SD card root. Merge the three folders. Check the paths below, including the leading dot in **.overlays**. Keep the empty **manual.flag** file so the plugin starts on demand.
4. Start kaiHEN, open Ultrahand with your configured shortcut (by default, hold **C** for half a second), then select **Switify**. The overlay starts the plugin.

~~~text
SD card root
├── config/Switify/ounce-ca.pem
├── kaihen/plugins/Switify/Switify.nso
├── kaihen/plugins/Switify/flags/manual.flag
└── switch/.overlays/Switify.ovl
~~~

### Pair and play

1. On your phone, open Spotify and tap the device picker on the Now Playing screen.
2. Choose **Switify S2**. If you see an older device called Switify, choose the one ending in **S2**. Users upgrading from older builds need to pair once with this new device.
3. Wait for **Online**, then open Home or Library and start a track. Close the overlay to leave playback running. Reopen it for controls, or use **Stop background playback** in Settings to end the service.

## Overlay troubleshooting

| Symptom | What to check |
| --- | --- |
| Ultrahand will not open | Check `kaihen/plugins/nx-ovlloader/nx-ovlloader.nso` and `switch/.overlays/ovlmenu.ovl`. Run Ultrahand Reload from the homebrew menu. |
| Missing cover art | Allow a few seconds for a new cover to load. Check that both the overlay and plugin were updated and restart kaiHEN. Some tracks may lack a supported image. |
| Dormant or Starting | Check the plugin path and `kaihen/plugin-status.txt`. In Switify Settings, try **Start playback service** and **Refresh connection**. |
| Phone cannot see Switify S2 | Open the overlay first. Allow Spotify local network access. Avoid guest Wi-Fi or networks that isolate devices. A saved login may skip discovery. |
| TLS error or clock warning | Correct the console date and time, confirm the PEM file is present, then restart the plugin. |
| Online but Login5 rejects the session | Confirm the bundled plugin is running. To reset pairing, stop the plugin and privately rename `config/Switify/credentials-s2-v2.json` to a backup, then restart and pair with **Switify S2** once. If it repeats, record the error instead of repeatedly signing in. |

**Privacy:** The SD card stores a reusable Spotify login. Never share credentials files, tokens, cookies, a complete config directory or unredacted logs. When reporting a problem, include the versions, last successful step and exact error. The new plugin leaves older `credentials.json` files alone.

**Uninstall:** Stop the service and power down. Remove the four files listed above. To remove the saved login too, remove the private Switify credentials you no longer need. Leave other plugins and shared loader files in place.

## Build from source

[Standalone NRO](switch2/NRO.md#build-from-source) · [Overlay and kaiHEN plugin](switch2/BUILD.md)

## Credits and licensing

Original application by HiroshiYamauchi and the [Switify contributors](https://github.com/DomazinUS/Switify/graphs/contributors). Switch 2 fork maintained by [JJTapiaXX](https://github.com/JJTapiaXX). Thanks to the kaiHEN, ounce-devkit, libultrahand, cspot and Bell projects. The [go-librespot discovery fix](https://github.com/devgianlu/go-librespot/commit/5555603) informed the new phone pairing flow.

The engine is GPL-3.0-or-later and the separately built overlay is GPL-2.0-only. See [LICENSE](LICENSE), [LICENSES](LICENSES), [third-party notices](THIRD_PARTY_NOTICES.md), [libkaihen license](switch2/libkaihen/LICENSE) and [upstream documentation](README.upstream.md). This project is independent of Spotify and Nintendo.

## ☕ Support My Work

If you enjoy my work and would like to support future projects, consider buying me a coffee!

[![Buy Me a Coffee via PayPal](https://img.shields.io/badge/%E2%98%95_Buy_Me_a_Coffee-FFDD00?style=for-the-badge&logo=paypal&logoColor=black)](https://www.paypal.com/donate/?hosted_button_id=VF366Q7L2QYJS)

*Donations are optional. Thank you for your support! ❤️*
