# E-Mount Protocol

## Purpose
This project implements the Sony E-Mount communication protocol on an Arduino-compatible board.
It supports three modes:

| Sketch | Mode | Description |
|--------|------|-------------|
| `LensEmulator/` | Lens emulation | Teensy acts as a lens; responds to a real or emulated body |
| `LensEmulator/` (LISTEN_ONLY) | Sniffer | Passively captures traffic between a real lens and a real body |
| `BodyEmulator/` | Body emulation | Teensy acts as a camera body; drives init and queries a real or emulated lens |

## Supported platforms
- Arduino Teensy 3.5

> **Note:** Both sketches use `#include "../lib/..."` for shared source files.
> This requires **Arduino IDE 2.x** or **arduino-cli**. Arduino IDE 1.x is not supported.

## Current state
- LensEmulator can emulate a manual-focus, manual-aperture lens well enough to satisfy a NEX-7.
- BodyEmulator completes the init handshake and sends periodic 0x04 lens-data queries.
  `requestAF()` and `requestAperture()` are provided for lens control; aperture byte offsets
  are not yet fully confirmed and marked with TODO comments.

## Repository layout

```
E-Mount/
|-- lib/                  Shared protocol library (Message, Constants, DebugTools)
|   |-- Constants.h       Pin assignments, protocol constants, lens response payloads
|   |-- DebugTools.h      Serial write helpers and hex debug output
|   |-- Message.h/.cpp    Base message class (parse + serialise)
|   +-- Message05.h/.cpp  0x05 lens-data message with aperture/AF helpers
|-- LensEmulator/
|   |-- Config.h          Set DEBUG, DEBUG_TIMING, LISTEN_ONLY
|   +-- LensEmulator.ino
+-- BodyEmulator/
    |-- Config.h          Set DEBUG, DEBUG_TIMING, VD_FREQUENCY_HZ
    +-- BodyEmulator.ino
```

## Protocol documentation
[Google Doc -- E-Mount protocol reverse engineering](https://docs.google.com/document/d/1iw54nzrF0bzQgLINpcP9F8Odd0N5cd7LjlwCDPTNZK0/edit#)

## Sample data
See [LexOptical/E-Mount-Traffic-Samples](https://github.com/LexOptical/E-Mount-Traffic-Samples)

## Building
1. Install the [Teensyduino add-ons](https://www.pjrc.com/teensy/td_download.html) for Arduino IDE 2.x.
2. Open either `LensEmulator/LensEmulator.ino` or `BodyEmulator/BodyEmulator.ino` in the IDE.
3. Edit the sketch's `Config.h` to set your desired mode flags.
4. Select **Teensy 3.5** as the board and upload.

## Electrical interface

To interface with a camera you can construct a jig using a macro extension tube (use a 16mm one
if possible as the wiring is difficult in a 10mm version). Meike brand is known to be workable.
There is no logic level translation needed or external components.

![Circuit Diagram](/circuitdiagram.png)

> **Pin assignments by mode** (see also [issue #1](https://github.com/LexOptical/E-Mount/issues/1)):

| Mode | PIN0 (Serial1 RX) | PIN1 (Serial1 TX) | PIN9 (Serial2 RX) | PIN10 (Serial2 TX) | PIN4 |
|------|-------------------|-------------------|-------------------|--------------------|------|
| LISTEN_ONLY | LENS7 (lens->body) | unused (PIN5) | BODY7 (body->lens) | -- | INPUT (VD in) |
| LensEmulator | body->lens (read) | LENS7 (lens->body write) | BODY7 (body->lens) | -- | INPUT (VD in) |
| BodyEmulator | LENS7 (lens->body read) | unused (PIN5) | -- | BODY7 (body->lens write) | OUTPUT (VD out) |

> The circuit diagram above shows LISTEN_ONLY / LensEmulator wiring.
> For BodyEmulator: also connect PIN10 to the BODY7 data line, and connect PIN4 as the VD clock output to the lens.
