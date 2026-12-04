# Download And Flash Releases

EastMesh release assets are published on:

- <https://github.com/xJARiD/MeshCore-EastMesh/releases>

## Start Here

If this is your first time flashing EastMesh firmware, the easiest path is:

1. Open <https://flasher.eastmesh.au/>.
2. Select the firmware that matches what the device will do.
3. Select the board that matches your exact hardware.
4. Select the version. The flasher defaults to the latest available release.
5. Select the image type:
   - `Update` for a normal firmware update
   - `Full Flash` for a clean full-image flash
6. Click `Flash Firmware`.
7. After flashing, finish setup with `Open MeshCore Config Panel` or the `Serial Console`.

If you are not sure which track you need, start with `observer-eastmesh` for a fixed repeater that should publish to MQTT. For Wi-Fi companion devices, use the official upstream MeshCore `*_companion_radio_wifi` firmware instead; EastMesh no longer publishes a companion Wi-Fi track.

## Pick Your Track

EastMesh publishes these release tracks:

| Track                             | Use it when                                                                                                   | Firmware filename suffix     |
| --------------------------------- | ------------------------------------------------------------------------------------------------------------- | ---------------------------- |
| `observer-eastmesh`               | You want a repeater with Wi-Fi and MQTT uplink, usually feeding broker visibility such as EastMesh/CoreScope. | `*_repeater_observer`        |
| `repeater-bridge-espnow`          | You want a local ESP-NOW bridge between nearby repeaters, without MQTT uplink or the EastMesh web panel.      | `*_repeater_bridge_espnow`   |
| `observer-eastmesh-bridge-espnow` | You want one repeater to provide both MQTT uplink and local ESP-NOW bridge duties.                            | `*_repeater_observer_espnow` |
| `observer-eastmesh-bridge-mqtt` | You want an observer that also relays mesh packets to other bridge nodes through an MQTT broker you run. | `*_repeater_observer_mqtt_bridge` |
| `room-server-eastmesh-bridge-mqtt` | You want a room server whose posts sync with other room servers over an MQTT broker, which also bridges and repeats mesh packets. | `*_room_server_mqtt_bridge` |

!!! note "ESP-NOW bridges are local; MQTT bridges use your own broker"

    ESP-NOW bridge tracks are for bridging two nearby repeaters that operate on different MeshCore radio configs, for example `Australia (Narrow)` and `Australia (Mid)`. They do not tunnel mesh traffic over the internet, WAN links, or VPNs.

    MQTT bridge tracks relay encrypted mesh packets through a peer MQTT broker you configure with `bridge.peer.host`. This is separate from the MQTT uplink brokers (`eastmesh-au`, `meshmapper`, `waev`) that observers publish telemetry to.

## Pick The Right Asset

Download the asset that matches your board and firmware type.

Examples:

- `heltec_v4_repeater_observer-v1.15.0-eastmesh-v2026.5.1-abcdef.bin`
- `heltec_v4_repeater_observer-v1.15.0-eastmesh-v2026.5.1-abcdef-merged.bin`
- `heltec_v4_repeater_bridge_espnow-v1.15.0-abcdef.bin`
- `heltec_v4_repeater_observer_espnow-v1.15.0-eastmesh-v2026.5.1-abcdef.bin`
- `heltec_v4_repeater_observer_mqtt_bridge-v1.18.0-eastmesh-v2026.11.1-abcdef.bin`
- `heltec_v4_room_server_mqtt_bridge-v1.18.0-eastmesh-v2026.11.1-abcdef.bin`

The important part is the board/env prefix:

- `*_repeater_observer`
- `*_repeater_bridge_espnow`
- `*_repeater_observer_espnow`
- `*_repeater_observer_mqtt_bridge`
- `*_room_server_mqtt_bridge`

## Which File To Flash

If you are using <https://flasher.eastmesh.au/>, choose the image type in the flasher:

- `Update` = normal firmware update
- `Full Flash` = clean full-image flash

If you are manually downloading files from GitHub Releases, use the filename instead:

Use the standard `.bin` file when you are updating an existing device with the same target and partition layout.

Use the `-merged.bin` file when you want a clean install after erasing flash. This is the full ESP32 image and is intended to be flashed from address `0x0`.

Practical rule:

- `.bin` = incremental update
- `-merged.bin` = erase and clean flash

## ExpressLRS Receivers (DakeFPV And Generic Unified)

Generic unified ExpressLRS ESP32-C3/LR1121 boards and the DakeFPV 2.4G 1W Nano Pro ship with ExpressLRS and usually have no USB socket. Every EastMesh build for these boards opens a setup network at https://192.168.4.1/ so you can configure it without serial: `EastMesh-Obs-XXXX` on observer builds, `EastMesh-Room-XXXX` on room server builds. First install matches the f3sty MeshCore path: load the EastMesh **application-only** `firmware.bin` through the ExpressLRS OTA updater.

Pick the track you want, the same as any other board:

- `<board>_repeater_observer-*.bin` (Observer)
- `<board>_repeater_observer_espnow-*.bin` (Observer ESP-NOW)
- `<board>_repeater_observer_mqtt_bridge-*.bin` (Observer MQTT bridge)
- `<board>_room_server_mqtt_bridge-*.bin` (Room Server MQTT bridge)

where `<board>` is `DakeFPV_2_4G_Nano_Pro` or `unified_esp32c3_lr1121_rx`.

Do **not** flash `-merged.bin` for the first install. That image is a full flash from `0x0` and does not match the ExpressLRS updater.

1. Power the module. The live first-flash network is **ExpressLRS RX** (password `expresslrs`).
2. Hold the user button for 5 seconds if the updater AP is not already up. The RGB LED changes for OTA mode.
3. Join **ExpressLRS RX** and open http://10.0.0.1/
4. Open the **Update** tab, choose the matching `firmware.bin`, and click Update.
5. ExpressLRS warns about a target mismatch and often reports that OTA flash failed. That is expected. The board then reboots as MeshCore.

This edition defaults to MeshCore radio **2483 MHz / 406.25 kHz / SF11 / CR4/5**, which is already the f3sty DakeFPV default. EastMesh's shared firmware base would otherwise start at 869.618 / 62.5 / SF8, so the preset is set explicitly on these targets only.

After MeshCore is running, these boards open an **open** setup network named `EastMesh-Obs-XXXX`, or `EastMesh-Room-XXXX` on room server builds (`XXXX` is the first four hex digits of the public key). There is no Wi-Fi password. Join it, open https://192.168.4.1/ (`http://192.168.4.1/` redirects), accept the certificate warning, and log in with admin password `password`. Set Wi-Fi and MQTT from the panel CLI. There is no USB serial on these modules.

Later firmware updates use MeshCore Wi-Fi OTA: hold the user button (GPIO9) for five seconds **after startup**, or run `start ota` from the panel. Join `MeshCore-OTA` and open http://192.168.4.1/update. Holding GPIO9 during reset enters the bootloader instead.

## Flashing Flow

1. Select firmware.
2. Select board.
3. Select version. The latest version is selected by default.
4. Select image type: `Update` or `Full Flash`.
5. Click `Flash Firmware`.
6. After flashing, use `Open MeshCore Config Panel` or the `Serial Console` for post-flash setup such as Wi-Fi, MQTT, bridge, or radio settings.

## Recommended Flasher

The recommended flasher is:

- <https://flasher.eastmesh.au/>

It includes native support for the common EastMesh firmware types and can also flash custom firmware files:

- `repeater_observer` firmware
- custom firmware files

For bridge releases, use the matching bridge option if the flasher shows one. Otherwise, download the release asset yourself and flash it as a custom firmware file.

Recommended usage:

- use `Update` when you are updating an existing device
- use `Full Flash` when you want a clean full-image flash

After flashing, there are two useful setup paths in the flasher.

### Open MeshCore Config Panel

Use `Open MeshCore Config Panel` to access the guided MeshCore setup tools:

- `Repeater Setup`
- `Console`

#### Repeater Setup

`Repeater Setup` is the guided first-time repeater flow.

It is the traditional way to configure a repeater after flashing, including:

- device name
- latitude and longitude
- admin and guest passwords
- radio settings, including preset selection
- advert interval
- flood advert interval
- flood max
- some advanced repeater settings

As of `v1.2.1`, the local repeater web panel also includes the same common repeater settings, so users can complete initial setup there and return for occasional troubleshooting or configuration changes. On observers that need maximum headroom, it is still best to disable the panel again when you are finished.

#### Console

`Console` is the raw CLI interface.

It is especially useful, and often required, for initial Wi-Fi setup on Wi-Fi-capable firmware tracks:

- `set wifi.ssid <your-ssid>`
- `set wifi.pwd <your-password>`

This applies to:

- `repeater_observer`
- `repeater_observer_espnow`

### Serial Console

Use `Serial Console` when you want to connect over USB and type CLI commands directly.

The flasher can connect and disconnect from the device over USB. It also includes preset CLI commands that populate the command input for easier setup:

- `set wifi.ssid`
- `set wifi.pwd`
- `get wifi.status`
- `get mqtt.status`
- `set web on`
- `get web.status`

For `set` commands, complete the command in the input box before sending it. For example, select `set wifi.ssid`, add your Wi-Fi network name, then press `Send`.

## Common First Steps

### Observer

`repeater_observer` builds include the EastMesh MQTT additions. Depending on the board, they may also include the local web panel.

Typical first steps after flashing:

- set `wifi.ssid`
- set `wifi.pwd`
- set `mqtt.iata`
- confirm `get mqtt.status`
- optionally set `mqtt.owner` and `mqtt.email`
- optionally enable a second broker such as `meshmapper` or `waev`

See the [Observer guide](./observer.md#setup).

### Observer ESP-NOW

`repeater_observer_espnow` builds combine the observer role with local ESP-NOW bridge support.

Typical first steps after flashing:

- set `wifi.ssid`
- set `wifi.pwd`
- set `mqtt.iata`
- confirm `get mqtt.status`
- check `get wifi.status` and note the connected Wi-Fi channel
- set `bridge.channel` to match that Wi-Fi channel
- set the same `bridge.secret` on every local ESP-NOW bridge node that should talk together

See [Observer ESP-NOW builds](./observer.md#observer-esp-now-builds).

### Observer MQTT Bridge

`repeater_observer_mqtt_bridge` builds combine the observer role with an MQTT packet bridge to a broker you run.

Typical first steps after flashing:

- do the normal observer steps above (`wifi.ssid`, `wifi.pwd`, `mqtt.iata`)
- set the peer broker with `bridge.peer.host`, `bridge.peer.port`, and `bridge.peer.username` / `bridge.peer.password` if the broker needs them
- set the same `bridge.secret` on every bridge node that should share traffic
- confirm traffic flows between the bridged nodes

See the [Observer MQTT Bridge guide](./observer-mqtt-bridge.md#setup).

### Room Server MQTT Bridge

`room_server_mqtt_bridge` builds are room servers with Wi-Fi, the room server web panel, an MQTT bridge, and room sync.

Typical first steps after flashing:

- set `wifi.ssid` and `wifi.pwd`
- open the web panel at the IP shown on the display or in `get wifi.status`
- pick the radio preset and AU region, then reboot
- set the bridge broker (`bridge.peer.host`, `bridge.peer.port`, and credentials if needed)
- set the same `bridge.topic` and `bridge.secret` on every room server that should share posts
- confirm `get bridge.status` and `get bridge.sync` both report `online`

See the [Room Server guide](./room-server.md#setup).

### Repeater ESP-NOW Bridge

`repeater_bridge_espnow` builds are for local ESP-NOW bridge nodes without MQTT uplink.

Typical first steps after flashing:

- configure the normal repeater settings for the board
- set the intended MeshCore radio preset/config
- set the same bridge channel and secret on the local bridge pair
- confirm both bridge repeaters are physically nearby enough for ESP-NOW to work
