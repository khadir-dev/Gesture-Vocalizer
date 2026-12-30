# Gesture Vocalizer

![Platform](https://img.shields.io/badge/Platform-Arduino_Nano-00979D)
![Language](https://img.shields.io/badge/Language-C%2FC%2B%2B-blue)
![Domain](https://img.shields.io/badge/Domain-Assistive_Technology-green)

A wearable embedded prototype that maps predefined hand gestures to prerecorded spoken messages, designed to support communication between signers and non-signers.

![Original prototype](images/prototype.jpeg)

## Overview
Five glove-mounted resistive flex sensors capture finger bending. Voltage-divider circuits convert resistance changes into analog signals. The Arduino Nano processes calibrated sensor readings using threshold-based pattern matching and commands a DFPlayer Mini to play the corresponding audio file from a microSD card.

## Hardware
| Component | Purpose |
|---|---|
| Arduino Nano (ATmega328P) | Sensor acquisition and control |
| Five flex sensors | Finger bending detection |
| 10 kΩ resistors | Voltage-divider signal conditioning |
| MPU6050 | Motion sensor (raw accelerometer and gyroscope acquisition) |
| DFPlayer Mini and microSD card | Prerecorded speech playback |
| Speaker | Audible output |
| Two language switches | Startup language selection (D3 and D5) |
| Lithium-ion battery | Portable power |
| Perfboard and glove | Wearable hardware assembly |

## Architecture
```mermaid
flowchart TD
    A[Five flex sensors] --> B[Voltage dividers]
    B --> C[Arduino Nano]
    D[Language switches] --> C
    I[MPU6050 via I2C] --> C
    C --> E[Threshold-based gesture recognition]
    E --> F[DFPlayer Mini]
    G[MicroSD audio files] --> F
    F --> H[Speaker]
```
The diagram reflects the supplied firmware; the original report diagram differs.

[Original report block diagram](images/original-block-diagram.png)

## Gestures demonstrated in the academic report
| Gesture | Spoken message |
|---|---|
| Victory | Victory |
| Come here | Come here |
| Okay | Okay |
| Rock and roll | Rock and roll |
| I love you | I love you |
| Super | Super |
| It hurts | It hurts |
| Washroom | Washroom |

![Gesture demonstrations](images/gesture-demonstrations.png)

## Firmware workflow
1. Acquire analog flex sensor readings.
2. Apply calibration and compare readings with predefined thresholds.
3. Identify a matching gesture pattern.
4. Select the corresponding audio message.
5. Command the DFPlayer Mini through its serial interface.

## Prototype results
The academic report documents a fabricated wearable prototype and eight gesture demonstrations. Quantitative accuracy, latency and battery runtime have not been independently verified.

![Wearable prototype](images/wearable-prototype.jpeg)

## Setup status
The original Arduino sketch is included in `firmware/GestureVocalizer/`. Audio files and exact power wiring are not supplied. The sketch has known defects and is preserved as submitted; it has not been compiled or hardware-tested here. See [firmware review](docs/firmware-review.md) before attempting playback.

## Limitations and future work
The prototype supports a limited predefined vocabulary, not full sign-language translation. Sensor calibration and similar finger positions can affect recognition. Future work includes validating the multilingual audio implementation, expanded vocabulary, wireless communication and machine-learning-based recognition.

## Team and acknowledgements
Academic mini project, Department of Electronics and Communication Engineering, Atria Institute of Technology, Bengaluru (2025–2026).

- Shaik Mohammad Khadir
- Siddesh Kumar S
- Pranav Koundinya K
- Rahil Rehman

Project guide: Prof. Shilpa M N.

## Publication status
Documentation prepared from the team's academic project report. Obtain team approval before public release of shared code, photographs or other project materials. No open-source license has been selected.
