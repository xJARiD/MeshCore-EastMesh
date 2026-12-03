# Unified ESP32-C3 LR1121 ExpressLRS receiver

EastMesh board support for generic unified ESP32-C3 / LR1121 ExpressLRS
receivers, ported from [f3sty/MeshCore](https://github.com/f3sty/MeshCore)
`v1.18.0-unified-rc2`.

These boards are tiny and usually have no USB socket. First install uses
the ExpressLRS OTA updater. After MeshCore is running, join the open
setup network `EastMesh-Obs-XXXX` (no Wi-Fi password) and open
https://192.168.4.1/ to reach the web panel. Later updates use MeshCore
Wi-Fi OTA (`start ota` or a 5-second button hold after startup).

## Default radio

EastMesh ships this edition at **2483 MHz, 406.25 kHz, SF11, CR4/5**.
That matches f3sty's DakeFPV Nano Pro default. EastMesh's shared
`arduino_base` would otherwise start at 869.618 / 62.5 / SF8, so the
preset is set explicitly here.

Generic LR1121 hardware is dual-band, so you can retune to 863–928 MHz
after flash if the board's RF frontend is sub-GHz.

## Initial flash (ExpressLRS OTA)

The shipped image is the **setup-AP edition** only. Use the
**application-only** `firmware.bin`, not `-merged.bin`.

1. Power the module.
2. Hold the user button for 5 seconds. The RGB LED changes for OTA mode.
3. Join the **ExpressLRS RX** Wi-Fi network (password `expresslrs`).
4. Open http://10.0.0.1/
5. On the **Update** tab, select `firmware.bin` and click Update.
6. ExpressLRS warns about a target mismatch and often reports that OTA
   flash failed. That is expected. The board then reboots as MeshCore.
7. Join the open setup network `EastMesh-Obs-XXXX` (no Wi-Fi password)
   and open https://192.168.4.1/. Log in with admin password `password`.
   Set Wi-Fi and MQTT from the panel CLI.

## After MeshCore is installed

Hold GPIO9 for five seconds **after startup**, or run `start ota`, to
join `MeshCore-OTA` and open http://192.168.4.1/update for a later
`firmware.bin` of the same target.
