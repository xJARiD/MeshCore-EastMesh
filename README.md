# MeshCore-EastMesh

MeshCore-EastMesh originates from the upstream MeshCore project:

- <https://github.com/meshcore-dev/MeshCore>

Credits to Scott Powell / Ripple Radios and the MeshCore contributors for the original firmware and project foundation.

EastMesh is a community-driven mesh network across Eastern Australia. This repository provides tailored builds of MeshCore, including Observer firmware that integrates with our CoreScope telemetry platform.

CoreScope (<https://core.eastmesh.au>) offers visibility into the network, including repeater status, observers, and mapping data.

**Observer builds feed EastMesh Core telemetry and are intended for Eastern Australia repeaters only**; running them elsewhere can skew shared network data.

## What This Repo Adds

- `*_repeater_observer` firmware targets with:
  - native WiFi
  - MQTT over WSS with JWT auth
  - optional local HTTPS config panel on supported ESP32 targets
- `*_repeater_observer_espnow` firmware targets that add a local ESP-NOW mesh bridge
- `*_repeater_bridge_espnow` firmware targets for a plain upstream-style repeater ESP-NOW bridge, without MQTT uplink or the EastMesh web panel
- `*_repeater_observer_mqtt_bridge` firmware targets that add an MQTT mesh bridge through a broker you run
- `*_room_server_mqtt_bridge` firmware targets: room servers with Wi-Fi, a web panel, an MQTT mesh bridge, and post sync between room servers
- EastMesh-specific release workflows and versioning on top of upstream MeshCore releases
- docs and release guidance for EastMesh users instead of the full upstream MeshCore docs set

## MQTT Bridges And Synced Rooms

The community asked for MQTT bridges and room servers that share posts, so we've built both:

- **Observer MQTT bridge** (`observer-eastmesh-bridge-mqtt`) links meshes that radio can't reach by relaying mesh packets through an MQTT broker.
- **Room Server MQTT bridge** (`room-server-eastmesh-bridge-mqtt`) is a room server whose posts sync with every other room server on the same broker and topic. It also bridges and repeats mesh packets.

Bridges aren't for everyone. Most repeaters should stay plain repeaters or observers, and a bridge should be a deliberate choice. Before you deploy one:

- **Every bridged packet is retransmitted on the other side.** Adverts, floods, and chat from one mesh are repeated over LoRa on the other, so both meshes carry more traffic and use more airtime. Bridging busy meshes can congest both.
- **Talk to the people who run the meshes you're joining.** A bridge links meshes that may have been kept separate on purpose, by region, radio config, or community. Don't bridge into a shared mesh without agreement.
- **Treat the broker as part of your network.** The bridge uses plain MQTT over TCP, not TLS. Use a broker with usernames and passwords, and don't run it open to the internet. Mesh messages stay MeshCore-encrypted end to end.
- **Check your radio settings before you connect.** A bridge transmits traffic from elsewhere, so set the correct regional radio preset first. New installs start on the upstream default, which is not the Australian band.
- **Room sync shares everything posted to the room.** Anyone with the same topic can read and post to every room on that topic. Posts made while a room server is offline are not delivered to it later.

Setup is in the [Observer MQTT Bridge](./eastmesh-docs/observer-mqtt-bridge.md) and [Room Server](./eastmesh-docs/room-server.md) guides.

## Releases

Prebuilt firmware is published on GitHub Releases:

- <https://github.com/xJARiD/MeshCore-EastMesh/releases>

For flashing guidance, including when to use `.bin` vs `-merged.bin`, see:

- [eastmesh-docs/releases.md](./eastmesh-docs/releases.md)

The custom firmware flasher site is:

- <https://flasher.eastmesh.au/>

## ExpressLRS Receivers (First Flash)

Generic unified ExpressLRS ESP32-C3/LR1121 boards and the DakeFPV 2.4G 1W Nano Pro ship with ExpressLRS and usually have no USB serial. The **only** EastMesh image for these boards is the setup-AP edition: after MeshCore boots it opens **EastMesh-Obs-XXXX** at https://192.168.4.1/. There is no first-flash image without that AP.

First install is ExpressLRS OTA with the **application-only** `firmware.bin` (not `-merged.bin`):

1. Power the module.
2. Hold the user button for 5 seconds if the updater AP is not already up. The RGB LED changes for OTA mode.
3. Join **ExpressLRS RX** (password `expresslrs`) and open http://10.0.0.1/
4. On the **Update** tab, select `firmware.bin` and click Update.
5. ExpressLRS warns about a target mismatch and often reports that OTA flash failed. That is expected. The board then reboots as MeshCore.
6. Join the open setup network **EastMesh-Obs-XXXX** (no Wi-Fi password) and open https://192.168.4.1/. Accept the certificate warning and log in with admin password `password`.

`XXXX` is the first four hex digits of the node's public key. Set Wi-Fi and MQTT from the panel CLI. Later updates use MeshCore OTA (`start ota` or a 5-second GPIO9 hold after startup), not ExpressLRS RX.

Full detail: [ExpressLRS Receivers](./eastmesh-docs/releases.md#expresslrs-receivers-dakefpv-and-generic-unified), plus the [DakeFPV](./variants/dakefpv_2_4g_nano_pro/README.md) and [unified ELRS](./variants/unified_esp32c3_lr1121_rx/README.md) board notes.

## Install uv

This repo uses `uv` for Python tooling and runs PlatformIO through `uv run`.

Official install docs:

- <https://docs.astral.sh/uv/getting-started/installation/>

Common install methods:

macOS and Linux:

```bash
curl -LsSf https://astral.sh/uv/install.sh | sh
```

Homebrew:

```bash
brew install uv
```

Windows PowerShell:

```powershell
powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"
```

## Common Repo Usage

Install tooling:

```bash
uv sync
```

List available build targets:

```bash
bash eastmesh-build.sh list
```

Build a single target:

```bash
uv run pio run -e heltec_v4_repeater_observer
```

Build with release-style version metadata:

```bash
export FIRMWARE_VERSION=v1.15.0
export EASTMESH_VERSION=v2026.5.1
bash eastmesh-build.sh build-firmware heltec_v4_repeater_observer
```

Flash a target:

```bash
uv run pio run -e heltec_v4_repeater_observer -t upload --upload-port /dev/tty.usbmodemXXXX
```

Open a serial monitor:

```bash
uv run pio device monitor --port /dev/tty.usbmodemXXXX --baud 115200
```

Build docs locally:

```bash
uv run --group docs zensical serve
uv run --group docs zensical build
```

## Key Files

- [`eastmesh-build.sh`](./eastmesh-build.sh)
  - EastMesh local/release build wrapper
  - injects `FIRMWARE_VERSION`, `CLIENT_VERSION`, and EastMesh release metadata
- [`build.sh`](./build.sh)
  - upstream MeshCore build wrapper retained to reduce future merge conflicts
- [`pyproject.toml`](./pyproject.toml)
  - Python tooling and docs dependencies
- [`platformio.ini`](./platformio.ini)
  - root PlatformIO config and ESP32 helper scripts
- [`variants/eastmesh/platformio.ini`](./variants/eastmesh/platformio.ini)
  - shared EastMesh observer env definitions
- [`examples/simple_repeater/MyMesh.cpp`](./examples/simple_repeater/MyMesh.cpp)
  - repeater CLI wiring, MQTT command surface, and web allowlist integration
- [`src/helpers/bridges/MQTTBridge.cpp`](./src/helpers/bridges/MQTTBridge.cpp)
  - bidirectional MQTT mesh bridge (peer broker TCP, topic `meshcore/bridge/packets`)
- [`src/helpers/mqtt/MQTTUplink.cpp`](./src/helpers/mqtt/MQTTUplink.cpp)
  - MQTT uplink implementation, HTTPS web panel, WSS/JWT handling, and repeater WiFi control
- [`RELEASE.md`](./RELEASE.md)
  - tag formats and release workflow behavior
- [`eastmesh-docs/`](./eastmesh-docs)
  - EastMesh-focused docs published to GitHub Pages
- [`docs/`](./docs)
  - upstream MeshCore docs retained to reduce future merge conflicts

## Key EastMesh Features

### MQTT Repeater Additions

- curated broker support for:
  - `eastmesh-au`
  - `meshmapper`
  - `waev`
  - `letsmesh-eu`
  - `letsmesh-us`
- WSS transport at `/mqtt`
- JWT auth using the device identity
- CLI controls for:
  - WiFi credentials
  - WiFi powersaving
  - board battery reporting on supported targets
  - MQTT endpoint enablement
  - MQTT packet and raw publishing
  - owner public key and email
  - local web panel enablement

### MQTT Mesh Bridge (Observer)

The `observer-eastmesh-bridge-mqtt` release track (`*_repeater_observer_mqtt_bridge`) bridges **raw mesh packets** between repeaters through a **peer MQTT broker you run**, on the fixed `meshcore/bridge/packets` topic. This is separate from the MQTT uplink to EastMesh/MeshMapper. Every observer board has one; list them with `bash eastmesh-build.sh list | grep _repeater_observer_mqtt_bridge`.

Room servers (`*_room_server_mqtt_bridge`) join the same bridge on the same broker and secret, and sync posts with each other.

Build and flash example:

```bash
uv run pio run -e Xiao_S3_WIO_repeater_observer_mqtt_bridge
uv run pio run -e Xiao_S3_WIO_repeater_observer_mqtt_bridge -t upload --upload-port COM10
```

After a **full flash erase**, flash the merged image at `0x0` instead of only `firmware.bin`:

```bash
uv run pio run -e Xiao_S3_WIO_repeater_observer_mqtt_bridge -t mergebin
uv run pio pkg exec -p tool-esptoolpy -- esptool.py --chip esp32s3 --port COM10 write_flash 0x0 .pio/build/Xiao_S3_WIO_repeater_observer_mqtt_bridge/firmware-merged.bin
```

Packets use magic `0xC03E`, a Fletcher checksum, and XOR encryption with `bridge.secret`. Duplicate detection limits loops when several nodes see the same traffic.

Broker setup (including a Mosquitto example), node configuration, gateway mode and troubleshooting are in the [Observer MQTT Bridge guide](./eastmesh-docs/observer-mqtt-bridge.md). Room servers are covered in the [Room Server guide](./eastmesh-docs/room-server.md).

### Local Web Panel

On supported `*_repeater_observer` ESP32 targets, the repeater can expose a local HTTPS config panel over WiFi.

Features include:

- password-gated access using the existing repeater admin password
- allowlisted CLI execution
- grouped quick actions
- light and dark themes
- optional disable via `set web off`

Recommended use is initial setup and occasional troubleshooting. On observer deployments, disable the panel again when finished if you want maximum MQTT heap headroom.

## Active GitHub Workflows

- `.github/workflows/eastmesh-build-observer-firmwares.yml`
- `.github/workflows/eastmesh-build-repeater-bridge-espnow-firmwares.yml`
- `.github/workflows/eastmesh-build-observer-espnow-firmwares.yml`
- `.github/workflows/eastmesh-build-observer-mqtt-bridge-firmwares.yml`
- `.github/workflows/eastmesh-build-room-server-mqtt-bridge-firmwares.yml`
- `.github/workflows/eastmesh-pr-build-check.yml`
- `.github/workflows/eastmesh-push-build-check.yml`
- `.github/workflows/eastmesh-github-pages.yml`

The upstream MeshCore workflows are retained under their original filenames to reduce merge conflicts. They are not part of the EastMesh release flow and should stay disabled in GitHub Actions for this repository.

The current release workflows intentionally focus only on:

- `repeater-bridge-espnow`
- `observer-eastmesh`
- `observer-eastmesh-bridge-espnow`
- `observer-eastmesh-bridge-mqtt`
- `room-server-eastmesh-bridge-mqtt`

## Release Tags

Current release tags are:

```bash
git tag repeater-bridge-espnow-v1.15.0
git tag observer-eastmesh-v2026.5.1
git tag observer-eastmesh-bridge-espnow-v2026.5.1
git tag observer-eastmesh-bridge-mqtt-v2026.7.0
git tag room-server-eastmesh-bridge-mqtt-v2026.10.1
```

Repeater ESP-NOW bridge uses the upstream MeshCore version in the tag.

Observer and room server tracks use:

- `OFFICIAL_MESHCORE_VERSION` from GitHub Actions variables as `FIRMWARE_VERSION`
- the EastMesh tag version as `EASTMESH_VERSION`

See [RELEASE.md](./RELEASE.md) for the full release flow.

## Documentation

Published docs site:

- <https://xjarid.github.io/MeshCore-EastMesh/>

Current docs pages:

- [Home](./eastmesh-docs/index.md)
- [Download and Flash Releases](./eastmesh-docs/releases.md)
- [Build Locally With uv](./eastmesh-docs/local-builds.md)
- [Observer](./eastmesh-docs/observer.md)
- [Observer MQTT Bridge](./eastmesh-docs/observer-mqtt-bridge.md)
- [Room Server](./eastmesh-docs/room-server.md)
- [CLI Reference](./eastmesh-docs/custom-cli.md)
- [Web Panel](./eastmesh-docs/web-panel.md)
