# Firmware review

## Wiring inferred from sketch

| Signal | Nano pin |
|---|---|
| Thumb / index / middle / ring / little | A6 / A3 / A2 / A1 / A0 |
| MPU6050 SDA / SCL | A4 / A5 (standard Nano I2C) |
| DFPlayer TX / RX | D9 / D10 (Arduino RX / TX) |
| Language switches | D3 / D5 |

Switches require defined LOW states via external pull-downs. Verify module voltage compatibility, common ground and regulated power before wiring.

## Software
Arduino IDE, Arduino AVR Boards, DFRobotDFPlayerMini library, built-in Wire and SoftwareSerial. Serial and audio UART: 9600 baud.

## Calibration
Thumb 782, index 855, middle 782, ring 718, little 825. ADC values at or above threshold are classified as bent. These are original calibration values, not universal constants.

## Audio configuration
Actual language offsets: 1, 11, 21, 31. Announcements: 41–44. Third language is inconsistently labeled Tamil and Kannada. Language is selected only during setup. Audio files are missing; verify actual track order on the SD card.

## Known issues (static review only)
- Gesture IDs 11–15 index beyond the gestureTracks array (valid indices 0–10). Do not assume these gestures work.
- DFPlayer volume 50 exceeds its documented 0–30 range.
- Unconditional all-bent branch shadows the later it-hurts branch.
- Motion confirmation reads only the IMU again; finger states remain stale. This makes the you-are-beautiful transition impossible as written.
- Gesture 13 is used for two different phrases.
- Printed audio ranges and switch labels disagree with actual constants.
- No I2C read-length/error checks; no flex hysteresis or switch debounce.
- Report gesture labels differ from firmware labels. No measured accuracy or multilingual playback validation supplied.

Original code is preserved without modifications. Resolve the intended track mapping before editing or testing.
