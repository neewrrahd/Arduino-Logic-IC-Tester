# Hardware Pin Configuration

This file records the functional Arduino pin assignments declared in `src/FINALSMICROLAB.ino`. It is not a substitute for checking the actual PCB traces and ZIF socket pin mapping.

| Arduino pin | Firmware label | Role |
|---|---|---|
| D2 | `GATE1_A` | Gate 1 input A / NOT 1 input |
| D3 | `GATE1_B` | Gate 1 input B |
| D4 | `GATE1_Y` | Gate 1 output / NOT 1 output |
| D5 | `GATE2_A` | Gate 2 input A / NOT 2 input |
| D6 | `GATE2_B` | Gate 2 input B |
| D7 | `GATE2_Y` | Gate 2 output / NOT 2 output |
| D8 | `GATE3_A` | Gate 3 input A / NOT 3 input |
| D9 | `GATE3_B` | Gate 3 input B |
| D10 | `GATE3_Y` | Gate 3 output / NOT 3 output |
| D11 | `GATE4_A` | Gate 4 input A / NOT 4 input |
| D12 | `GATE4_B` | Gate 4 input B |
| D13 | `GATE4_Y` | Gate 4 output / NOT 4 output |
| A2 | `NOT5_IN` | NOT 5 input |
| A3 | `NOT5_OUT` | NOT 5 output |
| A0 | `TEST_BUTTON` | Test button, active low |
| A1 | `RESET_BUTTON` | Reset button, active low |
| A4 | I2C SDA | LCD data |
| A5 | I2C SCL | LCD clock |

The LCD is configured as a 16×2 display at I2C address `0x27`. Both push-button inputs use `INPUT_PULLUP`.
