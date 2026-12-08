# Smart Air Purifier

ESP32 firmware and a local dashboard for a DIY air purifier. The default build generates simulated particle, climate, and fan RPM readings every two seconds. An opt-in bench build reads the PMS7003T and controls 25 kHz fan PWM in automatic and manual modes. The bench build also measures tachometer pulses for the RPM gauge when the tach signal is wired.

## Current hardware and bench status

| Hardware | Status |
| --- | --- |
| ESP32-WROOM-32 30-pin development board | Powered by the MINI560 during operation. USB serial was verified at `/dev/cu.usbserial-0001`. |
| 12 V USB-C PD trigger | Measured 11.89 V. |
| MINI560 Pro buck converter | Measured 4.98 V. |
| PMS7003T PM, temperature and humidity sensor | Live readings verified through the G7 breakout. |
| ARCTIC P14 Pro PST 140 mm, 12 V, 4-pin fan | Passed the 12 V spin test and ran with the filter installed. PWM uses GPIO25 through a 2N2222. Tach uses GPIO27. RPM calibration is pending. |
| 3 A fuse, 2N2222 and 1 kΩ resistor | Used in the bench wiring. The 10 kΩ resistor is unavailable. |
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

Arduino CLI 1.6.0 compiled the sketch with ESP32 core 3.3.12 for ESP32 Dev Module. The build used 75% of program storage and 16% of global RAM. Host checks exercised the two-second sample clock across timer rollover, the rolling history buffer, manual and automatic duty, and simulated RPM decay. The dashboard script was exercised with mocked HTTP and DOM for polling, fan settings and reconnect behavior. The simulator was uploaded to the physical ESP32 with user approval. The flash hash, mDNS hostname, dashboard HTTP response, advancing samples, and history endpoint were verified. The live REST API passed simulated manual duty, RPM, power-off decay, and automatic mode checks. The user also verified the dashboard slider and confirmed recovery after interrupting and restoring Wi-Fi on the physical ESP32.

User approval is required before uploading to the physical ESP32. Once approved, confirm the serial port and close Arduino IDE's Serial Monitor if it is using that port.

```sh
"$ARDUINO_CLI" --config-file arduino-cli.yaml board list
"$ARDUINO_CLI" --config-file arduino-cli.yaml upload --fqbn esp32:esp32:esp32 \
  --port /dev/cu.usbserial-0001 --input-dir build firmware/AirPurifier
```

Open [the dashboard](http://airpurifier.local/) from any phone, tablet, or computer that can reach the ESP32 on the local network. Guest Wi-Fi, client isolation, or separate VLANs can block access. If mDNS discovery is unavailable, use the IP address printed in the serial log. The dashboard displays the reported Wi-Fi status while it can reach the ESP32 and shows a retry status when contact is lost. Check that readings change every two seconds, history grows, the mode and slider update duty and RPM, and switching power off sets duty to zero while simulated RPM decays. Interrupt and restore the Wi-Fi connection to check dashboard recovery and mDNS discovery. Keep the sensor and fan disconnected for these checks.

## Hardware bench build and wiring

The firmware uses **GPIO25** for PWM through the 2N2222, **GPIO26** for sensor UART RX, and **GPIO27** for fan tach. Use the GPIO labels on the ESP32 PCB. Compile without the flag below for the simulator.

```sh
"$ARDUINO_CLI" --config-file arduino-cli.yaml compile --build-path build/bench \
  --build-property compiler.cpp.extra_flags=-DAIR_PURIFIER_BENCH=1 firmware/AirPurifier
```

After upload approval, use `--input-dir build/bench` in the upload command. The hardware build starts in Automatic with fan power enabled. It holds a 0% fan command until it receives a valid PM2.5 sample, then follows the PM2.5 thresholds. It requests 0% when readings are missing or stale, and resumes when samples return. The RPM gauge uses GPIO27 tach pulses, independently of the PWM duty command. The dashboard power control requests a PWM stop while the fan still has 12 V. With the ESP32 resetting or unpowered, the fan can run at full speed. Keep the fan unpowered while flashing. Once the firmware is running, the fan can start automatically as soon as valid sensor data arrives.

### Current wiring diagram

Wire with PD and Mac USB unplugged. The MINI560 powers both the sensor and the ESP32 during normal operation.

```text
PD +12 V ── [3 A fuse] ──┬──────────── Fan main connector pin 2 (+12 V)
                         └──────────── MINI560 IN+

MINI560 OUT+ (~5 V) ─────┬──────────── ESP32 5 V input
                         └──────────── G7 VCC

PD negative / common ground ──┬────── Fan main connector pin 1 (GND)
                               ├────── MINI560 IN−
                               ├────── ESP32 GND (either GND pin)
                               └────── 2N2222 emitter (left)
MINI560 OUT− ──────────────────────── G7 GND
(MINI560 IN− and OUT− share ground internally.)

ESP32 D25 ── [1 kΩ] ───────────────── 2N2222 base (middle)
2N2222 collector (right) ───────────── Fan main connector pin 4 (PWM)
Fan main connector pin 3 (tach) ───── ESP32 D27 (internal 3.3 V pull-up)
G7 TX (3.3 V UART) ────────────────── ESP32 D26
G7 RX, SET and RESET ──────────────── leave disconnected
```

The 2N2222 leads are shown with the marked flat face forward and leads pointing down. An optional 4.7–22 kΩ base-to-emitter pull-down holds the transistor off while D25 floats. The fan may briefly run at full speed when both rails start together. Use the main four-wire connector and follow the tach signal checks below.

**For a Mac USB upload:** unplug PD and disconnect the MINI560 `OUT+` branch from the ESP32’s 5 V pin. Plug Mac USB into the ESP32 only after that branch is disconnected. After flashing, unplug Mac USB before reconnecting buck power.

Verify the G7 board and cable end to end before applying power. The **sensor-side** Plantower pin assignments are VCC on pins 1/2, GND on pins 3/4 and TXD on pin 9. Match the keyed orientation using the sensor drawing and verify the corresponding breakout pads with a meter. Treat any separate white connector according to its own board markings and continuity map. Check ~5 V and its polarity at the breakout with the sensor disconnected. [Plantower PMS7003T pinout and UART protocol](https://www.jayeshtraders.com/product/pms7003t-dust-sensor/?attachment_id=1574&download_file=0pk6velf2gxpg)

The user measured +4.98 V between G7 VCC and GND with the sensor unplugged. The bench firmware was uploaded with approval and verified on the local API with Wi-Fi connected, manual PWM available, and 0% fan duty. These were verified later during the combined buck-power test below.

With the ESP32 and sensor powered by the MINI560 and the fan disconnected, the first attempt produced three PMS7003T samples before data stopped. After reseating the connections, the user measured 4.98 V at the buck output and ESP32 power input under load. The local API reported live readings over Wi-Fi and advanced from tick 42 to 45. With the fan connected, the API reported a 100% manual duty command, and the user confirmed the fan was working and particle readings dropped with the filter in place. The user reported tach readings up to 4,700 RPM. A read-only API check reported 4,421 RPM at 100% duty in Automatic mode. The full duty and stop sequence and independent RPM calibration remain to be recorded.

### Bench sequence

1. Map and wire the fuse holder and finish both static fan states below. Power down before replacing the static test lead with GPIO25.
2. After the approved firmware upload, first test the **sensor by itself** with the fan’s 12 V branch disconnected. Open the dashboard and check PM1.0, PM2.5, PM10, temperature, humidity and new history points. The screen shows a waiting state until a valid frame arrives and after 10 seconds without a valid frame.
3. Secure and connect the fan with power off. After startup, select Manual and try 25%, 50%, 100%, then switch fan power off. Verify speed changes in the correct direction and the fan stops. Keep tach disconnected for this test. [ARCTIC fan specification and connector diagram](https://www.arctic.de/media/6f/a5/ea/1753621678/Spec_Sheet_P14_Pro_PST_EN.pdf#page=2)

### Tachometer and RPM gauge

ARCTIC identifies pin 3 on the main four-wire fan connector as the tachometer output. Use the connector with all four wires. The PST daisy-chain connector omits a tach connection. The 4-wire PWM fan specification describes an open-collector or open-drain output with two pulses per revolution. The ARCTIC product sheet does not specify these electrical details for this model, so verify the waveform and compare RPM on the bench. [ARCTIC pinout and speed curve](https://www.arctic.de/media/6f/a5/ea/1753621678/Spec_Sheet_P14_Pro_PST_EN.pdf#page=2) · [4-wire fan electrical specification](https://www.mikrocontroller.net/attachment/625147/intel-4wire-pwm-fans-specs.pdf#page=9)

1. With the tach wire disconnected from the ESP32, verify the output is open-collector/open-drain and can be pulled up to 3.3 V. If probing, use an oscilloscope to confirm the high and low levels. A DC multimeter can flag a clearly excessive voltage but cannot prove that the peaks are safe. Use a 3.3 V-compatible interface if an unknown or higher-voltage signal cannot be verified.
2. With power off, connect main fan pin 3 to ESP32 **D27 (GPIO27)**, using the existing common ground. The bench firmware enables the ESP32’s internal pull-up, so a separate 10 kΩ resistor is unnecessary for a short bench lead after confirming the output. Use a 3.3 V pull-up for this signal. [Espressif GPIO pull-up documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/gpio.html)
3. Before plugging in Mac USB for upload, unplug PD and disconnect the buck’s 5 V feed to the ESP32. Keep the fan unpowered until the upload has completed. After restoring bench power, try **25%, 50%, 100%, then stop**. Let the gauge settle for a few seconds at each setting. Expect rising RPM and roughly **2,500 RPM** at full speed. Cross-check with the ARCTIC curve or an independent tachometer before treating the two-pulse calibration as confirmed.

The gauge measures falling edges over roughly two seconds. It starts with a 2,500 RPM scale and expands in 500 RPM steps when the reported reading exceeds the scale. A reported 4,700 RPM extends it to 5,000. ARCTIC lists 2,500 RPM at the top of the specified range, so the reported tach values need independent validation of the fan model and tach signal. RPM is null until a window completes, and when a running duty is commanded with no tach pulses. At a stop duty, a completed window with no pulses reads 0 RPM.

The automatic-mode and RPM build was uploaded with approval. The live dashboard served both features. That build started in manual mode with the fan off. The automatic-start update was uploaded with approval and verified through the live API. It booted into Automatic with fan power enabled and commanded 100% after receiving a valid sample. The live page served the adaptive RPM gauge. Hardware validation of the full automatic speed response and tachometer calibration remains pending.

## Dashboard and REST API

| Method and route | Response or input |
| --- | --- |
| `GET /` | Self-contained dashboard served from flash. |
| `GET /api/state` | Simulation flag, sample interval, ESP32 Wi-Fi status, current particle and climate sample, and fan power, mode, manual setpoint, duty and RPM. In bench mode, sample is null if unavailable. RPM is null until sampled or when a running duty produces no tach pulses. |
| `GET /api/history` | Up to 150 samples, oldest first. Each tick represents a two-second interval since boot. |
| `PUT /api/fan` | Form-encoded `power=on\|off`, `mode=auto\|manual` and integer `manualPercent=0..100`. Returns updated state. Invalid settings return HTTP 400. |

```sh
curl http://airpurifier.local/api/state
curl -X PUT -d 'power=on&mode=manual&manualPercent=60' http://airpurifier.local/api/fan
```

PM readings are in µg/m³, temperature is in °C, and relative humidity is a percentage. The PM2.5 demo bands are below 12, 12 to below 25, 25 to below 40, and 40 or above. Automatic duty is 25%, 45%, 70%, and 100% across those bands. The gauge displays concentration on a 0–60 µg/m³ scale. Fan power sets the duty command to zero while sampling continues. In the bench build automatic mode uses live PM2.5 and requests zero duty if sensor readings are unavailable. History and fan settings reset on reboot. The dashboard and API run without external services and are accessible to clients on the local network.

## Project layout

- `AirPurifier.ino` wires the sampling, network, and HTTP modules together.
- `Purifier.*` owns simulation, fan settings, and the bounded history buffer.
- `LocalNetwork.*` handles Wi-Fi retries and mDNS registration.
- `WebInterface.*` serves the dashboard and implements the REST API.
- `Dashboard.h` embeds the interface, chart rendering, and polling script.

## Pending phases

The replacement soldering iron and G7 adapter have arrived. The fan spins on the 12 V supply. On the TO-92 transistor marked `2N / 2222 / A331`, both junctions measured 690 mV and the meter read hFE 250 with the left lead in E and right lead in C, versus 0 reversed. With the marked face forward and leads down, the measured order is emitter, base, collector.

Resume by mapping the four fuse-holder prongs with the supply unplugged and the fuse removed. Confirm continuity within each terminal pair and an open circuit between pairs. Secure and insulate the holder in series between PD positive and fan pin 2, then verify end-to-end continuity with the fuse installed and an open circuit with it removed. The holder wiring and static fan test are pending.

For the static test, keep the ESP32 on Mac USB and join PD negative, fan pin 1, ESP32 ground, and the transistor emitter. Connect the collector to fan pin 4 and leave fan pin 3 disconnected. Use the available 1 kΩ resistor from base to ground for the full-speed test, then from base to ESP32 3V3 for the stop test. Switch both supplies off before moving the resistor lead. The 10 kΩ resistor is unavailable. Proceed to the 25 kHz PWM firmware test after both static states pass.

1. Record the full PWM sweep and stop test on the assembled hardware.
2. Validate tach signal levels and compare reported RPM against an independent measurement.
3. Verify automatic fan response across the PM2.5 thresholds.
