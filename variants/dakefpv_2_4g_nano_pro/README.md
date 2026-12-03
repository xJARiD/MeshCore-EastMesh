# DakeFPV 2.4G Nano Pro

EastMesh board support for the DakeFPV 2.4G 1W Nano Pro, ported from
[f3sty/MeshCore](https://github.com/f3sty/MeshCore) `v1.18.0-unified-rc2`.

ESP32-C3 / LR1121 using the ExpressLRS
[Generic C3 LR1121 layout](https://github.com/ExpressLRS/targets/blob/master/RX/Generic%20C3%20LR1121.json)
and [DakeFPV 1W overlay](https://github.com/ExpressLRS/targets/blob/master/targets.json).

## Default radio

- **2483 MHz, 406.25 kHz, SF11, CR4/5**
- This is already f3sty's DakeFPV default. EastMesh's shared `arduino_base`
  would otherwise start at 869.618 / 62.5 / SF8, so it is set explicitly.
- The board accepts 2400–2500 MHz only.
- TX settings are nominal board output dBm (14–30, default 20 = 100 mW).
  The driver maps those through the ELRS calibration table.

## Initial flash (ExpressLRS OTA)

These modules ship with ExpressLRS. Flash MeshCore's **application-only**
`firmware.bin` (not `-merged.bin`) through the ExpressLRS web updater.
The ExpressLRS partition layout is kept for this variant.

1. Power the module.
2. Hold the user button for 5 seconds. The RGB LED changes for OTA mode.
3. Join the **ExpressLRS RX** Wi-Fi network (password `expresslrs`).
4. Open http://10.0.0.1/
5. On the **Update** tab, select `firmware.bin` and click Update.
6. ExpressLRS warns about a target mismatch and often reports that OTA
   flash failed. That is expected. The board then reboots as MeshCore.

## After MeshCore is installed

These modules have no USB serial. MeshCore opens an **open** setup network
named `EastMesh-Obs-XXXX` (`XXXX` is the first four hex digits of the
public key). There is no Wi-Fi password.

1. Join `EastMesh-Obs-XXXX`.
2. Open https://192.168.4.1/ (`http://192.168.4.1/` redirects).
3. Accept the certificate warning and log in with admin password `password`.
4. In the panel CLI, set `wifi.ssid`, `wifi.pwd`, and `mqtt.iata`.

Later firmware updates: hold GPIO9 for five seconds **after startup**
(holding it during reset enters the bootloader), or run `start ota` from
the panel. Join `MeshCore-OTA` and open http://192.168.4.1/update.

## Output power

| Setting (output dBm) | Nominal output | LR1121 drive dBm |
| --- | --- | --- |
| 14 | 25 mW | -17 |
| 17 | 50 mW | -13 |
| 20 | 100 mW | -9 |
| 24 | 250 mW | -5 |
| 27 | 500 mW | -2 |
| 30 | 1 W | 5 |
