# Smart Air Purifier project instructions

## Current phase

Develop and verify the simulation firmware for the 30-pin ESP32-WROOM-32. The previous Arduino IDE sketch passed upload, 115200-baud serial heartbeat, Wi-Fi, HTTP and mDNS. The new sketch is in `firmware/AirPurifier`. See README.md for build commands, API details and the bench checklist.

## Hardware context

The ESP32 is powered by Mac USB. The 12 V USB-C PD trigger measured 11.89 V, and the MINI560 Pro buck measured 4.98 V. The PMS7003T sensor and ARCTIC P14 Pro PST 140 mm 12 V four-pin fan are disconnected. The G7 breakout and cable are on order. A 3 A fuse, 2N2222, 1 kΩ and 10 kΩ resistors, and cylindrical HEPA and activated carbon filter are available.

## Development rules

- Keep all readings, fan RPM and fan control clearly labelled as simulated in this phase. Keep application GPIO outputs inactive.
- Ask for user approval before any firmware upload. Compile and exercise code locally first.
- Keep Wi-Fi credentials in ignored `firmware/AirPurifier/secrets.h`. Use placeholder values for build-only verification and avoid printing credentials from legacy sketches or local files.
- Use the ESP32 Dev Module FQBN `esp32:esp32:esp32` for the stated hardware. The previous upload used ESP32-WROOM-DA Module. Confirm the physical module marking and flash size before uploading.
- Keep the dashboard self-contained on the local network, poll every two seconds, and preserve port 80 and `airpurifier.local`.
- Verify each phase before advancing. After the simulation bench pass, verify the PMS7003T and G7 adapter pinout and UART levels, then verify the fan PWM electrical interface and tachometer signal before hardware integration. The PWM target is 25 kHz.
