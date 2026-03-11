# E-Mount Protocol
## Purpose
This project is to implement the E-Mount communication protocol on an Arduino compatible board. You will need to have a device that can opereate a UART at 750kBaud. 

## Supported platforms
- Arduino Teensy 3.5 

## Current state
Can emulate a manual focus manual aperture lens well enough to convince a NEX7.

## Protocol documenation
We have documented the protocol [here](https://docs.google.com/document/d/1iw54nzrF0bzQgLINpcP9F8Odd0N5cd7LjlwCDPTNZK0/edit#).

## Sample data
See [LexOptical/E-Mount-Traffic-Samples](https://github.com/LexOptical/E-Mount-Traffic-Samples)

## Building
You need to setup the [Teensyduino add-ons](https://www.pjrc.com/teensy/td_download.html) for Arduino Studio. The project should then build in the Arduino Studio normally.

## Electrical interface
To interface with a camera you can construct a jig using a macro extension tube (use a 16mm one if possible as the wiring is difficult in a 10mm version). Meike brand is known to be workable. There is no logic level translation needed or external components

![Circuit Diagram](/circuitdiagram.png)

Appologies for the quality of the above diagram (it's easier than modeling the whole Teensy in Eagle)

> **Note on pin assignments (see issue [#1](https://github.com/LexOptical/E-Mount/issues/1)):** The circuit diagram above reflects the **LISTEN_ONLY** wiring, where Teensy PIN0 (Serial1 RX) is connected to the LENS7 data line for passive sniffing.
>
> When operating in **non-LISTEN_ONLY mode** (emulating a lens), the firmware also uses **PIN1 (Serial1 TX)** to send data back to the camera body. In this mode, PIN1 must also be connected to the LENS7 data line. The firmware automatically selects the correct TX pin in `setup()` based on the `LISTEN_ONLY` flag in `Config.h`.
>
> | Mode | PIN0 (Serial1 RX) | PIN1 (Serial1 TX) | PIN9 (Serial2 RX) |
> |------|-------------------|-------------------|-------------------|
> | LISTEN_ONLY | LENS7 (lens->body) | unused (routed to PIN5) | Body->lens line |
> | Emulation | Body->lens line | LENS7 (lens->body) | Body->lens line |
