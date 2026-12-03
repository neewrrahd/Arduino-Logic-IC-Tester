# Arduino Logic IC Tester

An Arduino Nano-based digital logic IC tester developed as a Microprocessor Systems laboratory project at National University Fairview. The prototype uses a ZIF socket, push-button controls, and a 16×2 I2C LCD to test supported logic ICs by applying input combinations and comparing the observed outputs with their expected truth-table values.

> **Firmware note:** `src/FINALSMICROLAB.ino` is the confirmed firmware used with the completed physical prototype. The source-code listing inside the accompanying academic PDF represents an earlier implementation and does not match every detail of this final firmware.

## Project Overview

The tester attempts to identify an inserted IC automatically, then checks its logic gates. The LCD displays testing progress and the overall result, while the Serial Monitor provides diagnostic messages.

### Supported ICs in the final firmware

| IC number | Logic function | Test coverage |
|---|---|---|
| 7408 | Quad 2-input AND | Four gates; all four input combinations per gate |
| 7432 | Quad 2-input OR | Four gates; all four input combinations per gate |
| 7400 | Quad 2-input NAND | Four gates; all four input combinations per gate |
| 7404 | Hex inverter (NOT) | Five connected inverter channels in this prototype; both input states per channel |

The 7404 is a six-inverter IC, but this prototype firmware tests five connected inverter channels.

## Prototype Gallery

### Completed PCB prototype

![Front view of the completed IC tester](images/prototype-front.jpg)

![Back view of the completed PCB](images/prototype-back.jpg)

### Earlier breadboard setup

![Breadboard prototype](images/breadboard-prototype.jpg)

## Main Features

- Automatic identification attempt for the four supported IC types.
- Truth-table testing of the supported AND, OR, NAND, and NOT logic functions.
- Testing of all four connected gates for the quad two-input logic ICs.
- Testing of five connected inverter channels for the 7404.
- 16×2 I2C LCD feedback for testing progress and final status.
- Test-button input and reset-button input defined in the firmware.
- Serial Monitor output at 9600 baud for diagnostic information.

## Hardware Components

The submitted project documentation lists the following main components:

- Arduino Nano
- 40-pin ZIF socket
- 16×2 I2C LCD module
- Push button (listed in the submitted project report)
- PCB
- 9V battery (listed in the submitted project report; verify the actual power wiring before powering the board)

## Pin Configuration

The following functional assignments are taken directly from the final firmware. The ZIF socket wiring must match these signal roles.

| Arduino pin | Firmware signal | Function |
|---|---|---|
| D2 | `GATE1_A` | Gate 1 input A / NOT channel 1 input |
| D3 | `GATE1_B` | Gate 1 input B |
| D4 | `GATE1_Y` | Gate 1 output / NOT channel 1 output |
| D5 | `GATE2_A` | Gate 2 input A / NOT channel 2 input |
| D6 | `GATE2_B` | Gate 2 input B |
| D7 | `GATE2_Y` | Gate 2 output / NOT channel 2 output |
| D8 | `GATE3_A` | Gate 3 input A / NOT channel 3 input |
| D9 | `GATE3_B` | Gate 3 input B |
| D10 | `GATE3_Y` | Gate 3 output / NOT channel 3 output |
| D11 | `GATE4_A` | Gate 4 input A / NOT channel 4 input |
| D12 | `GATE4_B` | Gate 4 input B |
| D13 | `GATE4_Y` | Gate 4 output / NOT channel 4 output |
| A2 | `NOT5_IN` | NOT channel 5 input |
| A3 | `NOT5_OUT` | NOT channel 5 output |
| A0 | `TEST_BUTTON` | Test button input |
| A1 | `RESET_BUTTON` | Reset button input defined in firmware; confirm the physical switch connection on the PCB |
| A4 / A5 | I2C | LCD SDA / SCL (Arduino Nano I2C pins) |

Both button inputs are configured with `INPUT_PULLUP`, so the firmware expects an active-low button press. The academic report lists one push button; verify the physical reset-button connection against the completed PCB before documenting the final wiring. The LCD is configured for I2C address `0x27` and a 16×2 display.

For the detailed physical circuit, consult `docs/IC-TESTER.pdf` and the images in `images/`.

## How It Works

1. Power on the Arduino Nano. The LCD displays the ready message.
2. Insert a supported IC into the ZIF socket in the correct orientation and ensure its power connections are correct.
3. Press the test button.
4. The firmware applies logic input patterns to the first gate and uses the observed output pattern to attempt to identify the IC.
5. It then tests the connected gates against the expected truth-table outputs.
6. The LCD displays the overall result (`ALL GATES OK` or `GATE ERROR`). More detailed messages are sent to the Serial Monitor.

## Software Requirements

- Arduino IDE
- Arduino Nano board support
- `LiquidCrystal_I2C` library
- Built-in Arduino `Wire` library

## Uploading the Firmware

1. Open `src/FINALSMICROLAB.ino` in Arduino IDE.
2. Install the `LiquidCrystal_I2C` library if it is not already installed.
3. Select **Arduino Nano** under **Tools → Board**.
4. Select the correct processor option and COM port for your Nano.
5. Connect the board and upload the sketch.
6. Open Serial Monitor at **9600 baud** to view diagnostic output.

## Project Photos and Documentation

- `images/prototype-front.jpg` — front view of the completed PCB prototype.
- `images/prototype-back.jpg` — back view of the PCB and traces.
- `images/breadboard-prototype.jpg` — earlier breadboard setup shown in the report.
- `images/circuit-diagram.png` — circuit schematic included in the report.
- `docs/IC-TESTER.pdf` — original 10-page academic project documentation.

## Known Limitations and Documentation Notes

- The final firmware supports 7408, 7432, 7400, and 7404. The older source-code listing in the PDF mentions 7402 and 7486, but those are **not** implemented in `FINALSMICROLAB.ino`.
- The PDF lists saving the last test result to EEPROM as a project condition. The final firmware provided here does not implement EEPROM result storage.
- The reset button is checked in the main program loop. The gate-testing routines use blocking delays, so the reset button is not continuously serviced during an active test sequence.
- The firmware's automatic identification is based on the output response of the first tested gate. Correct IC orientation, socket wiring, and power connections are essential.
- This is an academic prototype and should not be treated as a universal commercial IC tester.

## Team

**Project Leader**
- Dharrween F. Villasana

**Members**
- Axcel Rose Costes
- Joshua Enrico A. Malate
- Josh Diezel Sison
- John Mark A. Tan

**Institution:** National University Fairview  
**Course:** Microprocessor Systems  
**Project:** Final Project – IC Tester  
**Date performed/submitted:** June 18, 2025

---

Developed as an academic hardware and embedded-systems project.
