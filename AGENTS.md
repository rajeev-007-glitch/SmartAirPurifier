# Smart Air Purifier project instructions

## Current phase

The simulation phase is complete. Prepare and verify the opt-in PMS7003T and manual fan PWM bench build for the 30-pin ESP32-WROOM-32. The previous Arduino IDE sketch passed upload, 115200-baud serial heartbeat, Wi-Fi, HTTP and mDNS. The new sketch is in `firmware/AirPurifier`. See README.md for build commands, API details and the bench checklist.

## Hardware context

In normal operation the MINI560 powers both the ESP32 and PMS7003T. The PD trigger measured 11.89 V and the shared 5 V rail measured 4.98 V under the ESP32 and sensor load. The fan is on fused 12 V, and the measured 2N2222 lead order is E–B–C with its marked face forward and leads down. See the current wiring diagram in README.md. Disconnect the buck’s 5 V branch to the ESP32 and unplug PD before using Mac USB for an upload. Tach readings have appeared on the dashboard, with calibration still pending.

## Development rules

- Keep the default build simulated and application GPIO outputs inactive. The opt-in bench build uses GPIO25 for fan PWM and GPIO26 for sensor RX. The opt-in bench build reads fan tach on GPIO27 with a 3.3 V internal pull-up. Verify the output is safe for 3.3 V and validate pulses per revolution before treating RPM as calibrated.
- Ask for user approval before any firmware upload. Compile and exercise code locally first.
- Keep Wi-Fi credentials in ignored `firmware/AirPurifier/secrets.h`. Use placeholder values for build-only verification and avoid printing credentials from legacy sketches or local files.
- Use the ESP32 Dev Module FQBN `esp32:esp32:esp32` for the stated hardware. The previous upload used ESP32-WROOM-DA Module. Confirm the physical module marking and flash size before uploading.
- Keep the dashboard self-contained on the local network, poll every two seconds, and preserve port 80 and `airpurifier.local`.
- Verify each phase before advancing. After the simulation bench pass, verify the PMS7003T and G7 adapter pinout and UART levels, then verify the fan PWM electrical interface and tachometer signal before hardware integration. The PWM target is 25 kHz.
