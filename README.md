# Smart Air Purifier

ESP32 firmware and a local dashboard for a DIY air purifier. The current firmware generates simulated particle, climate, and fan RPM readings every two seconds. The fan controls change simulator state in RAM. The firmware has no application GPIO configuration for the sensor, fan PWM, or tachometer.

## Current hardware and bench status

| Hardware | Status |
| --- | --- |
| ESP32-WROOM-32 30-pin development board | Powered by Mac USB. Serial port was verified at `/dev/cu.usbserial-0001`. |
| 12 V USB-C PD trigger | Measured 11.89 V. |
| MINI560 Pro buck converter | Measured 4.98 V. |
| PMS7003T PM, temperature and humidity sensor | Disconnected. G7 breakout adapter and cable ordered. |
| ARCTIC P14 Pro PST 140 mm, 12 V, 4-pin fan | Disconnected. PWM target is 25 kHz for the hardware phase. |
| 3 A fuse, 2N2222, 1 kΩ and 10 kΩ resistors | Available for the hardware phase. |
| Cylindrical HEPA and activated carbon filter | Available for assembly. |

The earlier sketch passed Arduino IDE upload, serial heartbeat, Wi-Fi, HTTP and mDNS checks. It was inspected in the IDE's unsaved-sketch directory and served a static status page on port 80. The new sketch keeps port 80, the hostname `airpurifier.local` and serial logging at 115200 baud.

## Build on macOS

Use Arduino CLI from your PATH or the copy supplied with Arduino IDE. The following commands run from the repository root.

```sh
ARDUINO_CLI="$(command -v arduino-cli || printf '%s' '/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli')"
"$ARDUINO_CLI" version
"$ARDUINO_CLI" --config-file arduino-cli.yaml core list
```

If the Espressif core is missing, install the version used for this project.

```sh
"$ARDUINO_CLI" --config-file arduino-cli.yaml core update-index
"$ARDUINO_CLI" --config-file arduino-cli.yaml core install esp32:esp32@3.3.12
```

Copy `firmware/AirPurifier/secrets.example.h` to `firmware/AirPurifier/secrets.h` if it is missing. Set `WIFI_SSID` and `WIFI_PASSWORD` in the ignored local header before uploading. Placeholder values are sufficient for compilation.

```sh
"$ARDUINO_CLI" --config-file arduino-cli.yaml compile --build-path build firmware/AirPurifier
```

The sketch defaults select **ESP32 Dev Module** (`esp32:esp32:esp32`), the generic target for the stated ESP32-WROOM-32 board. The previously used **ESP32-WROOM-DA Module** has its own FQBN (`esp32:esp32:esp32da`). Confirm the module marking and flash size before the first upload of this sketch. [Espressif board selection guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/guides/tools_menu.html)

## Upload and bench verification

Arduino CLI 1.6.0 compiled the sketch with ESP32 core 3.3.12 for ESP32 Dev Module. The build used 75% of program storage and 16% of global RAM. Host checks exercised the two-second sample clock across timer rollover, the rolling history buffer, manual and automatic duty, and simulated RPM decay. The dashboard script was exercised with mocked HTTP and DOM for polling, fan settings and reconnect behavior. The simulator was uploaded to the physical ESP32 with user approval. The flash hash, mDNS hostname, dashboard HTTP response, advancing samples, and history endpoint were verified. Physical Wi-Fi interruption and fan-control interaction checks are pending.

User approval is required before uploading to the physical ESP32. Once approved, confirm the serial port and close Arduino IDE's Serial Monitor if it is using that port.

```sh
"$ARDUINO_CLI" --config-file arduino-cli.yaml board list
"$ARDUINO_CLI" --config-file arduino-cli.yaml upload --fqbn esp32:esp32:esp32 \
  --port /dev/cu.usbserial-0001 --input-dir build firmware/AirPurifier
```

Open [the dashboard](http://airpurifier.local/) from any phone, tablet, or computer that can reach the ESP32 on the local network. Guest Wi-Fi, client isolation, or separate VLANs can block access. If mDNS discovery is unavailable, use the IP address printed in the serial log. The dashboard displays the reported Wi-Fi status while it can reach the ESP32 and shows a retry status when contact is lost. Check that readings change every two seconds, history grows, the mode and slider update duty and RPM, and switching power off sets duty to zero while simulated RPM decays. Interrupt and restore the Wi-Fi connection to check dashboard recovery and mDNS discovery. Keep the sensor and fan disconnected for these checks.

## Dashboard and REST API

| Method and route | Response or input |
| --- | --- |
| `GET /` | Self-contained dashboard served from flash. |
| `GET /api/state` | Simulation flag, sample interval, ESP32 Wi-Fi status, current particle and climate sample, and fan power, mode, manual setpoint, duty and RPM. |
| `GET /api/history` | Up to 150 simulated samples, oldest first. Each tick represents a two-second interval since boot. |
| `PUT /api/fan` | Form-encoded `power=on\|off`, `mode=auto\|manual` and integer `manualPercent=0..100`. Returns updated state. Invalid settings return HTTP 400. |

```sh
curl http://airpurifier.local/api/state
curl -X PUT -d 'power=on&mode=manual&manualPercent=60' http://airpurifier.local/api/fan
```

PM readings are in µg/m³, temperature is in °C, and relative humidity is a percentage. The PM2.5 demo bands are below 12, 12 to below 25, 25 to below 40, and 40 or above. Automatic duty is 25%, 45%, 70%, and 100% across those bands. The gauge displays concentration on a 0–60 µg/m³ scale. Fan power controls simulated duty while sampling continues. History and fan settings reset on reboot. The dashboard and API run without external services and are accessible to clients on the local network.

## Project layout

- `AirPurifier.ino` wires the sampling, network, and HTTP modules together.
- `Purifier.*` owns simulation, fan settings, and the bounded history buffer.
- `LocalNetwork.*` handles Wi-Fi retries and mDNS registration.
- `WebInterface.*` serves the dashboard and implements the REST API.
- `Dashboard.h` embeds the interface, chart rendering, and polling script.

## Pending phases

1. Test automatic and manual fan control, the speed slider, and power from the live dashboard. Interrupt and restore Wi-Fi to verify that the dashboard and mDNS recover.
2. When the G7 adapter arrives, verify the exact PMS7003T pinout, breakout cable orientation, supply and UART logic levels against the sensor and adapter documentation.
3. Verify the exact fan connector pinout, PWM electrical interface, 2N2222 pinout and inversion, and tachometer pull-up voltage and pulses per revolution before connecting either fan signal to the ESP32. Confirm 25 kHz and duty polarity on the bench before enabling fan control.
4. Verify the power wiring and USB/external power arrangement before switching to buck power. Integrate sensor, PWM and tachometer in separate verified steps.
