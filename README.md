# PWM to MCP4725 Dual-DAC Bridge

Convert two PWM signals on Arduino Leonardo pins A0/A1 into true analog voltages using a pair of MCP4725 I2C DACs. The sketch measures the incoming duty cycle with `pulseIn()` and mirrors the level on each DAC channel, giving a smooth 0–5 V output (or whatever reference your DACs use).

## Features
- Samples two independent PWM inputs and transforms duty cycle into 12-bit DAC codes.
- Supports dual MCP4725 modules on the same I2C bus (addresses `0x60` and `0x61`).
- Non-blocking once deployed—serial output is optional and only used for debugging.
- Easily retargeted to other PWM frequencies by adjusting the pulse-in timeout.

## Hardware Requirements
- Arduino Leonardo (or any ATmega32U4 board with identical pin labels).
- Two MCP4725 breakout boards (e.g., Adafruit MCP4725 or compatible modules).
- Two PWM sources connected to analog pins A0 and A1 (they behave as digital pins here).
- Shared ground between the PWM sources, Arduino, and DAC boards.

## Wiring
| Signal | Arduino | Notes |
|--------|---------|-------|
| PWM channel 0 input | A0 | Feed your first PWM source here. |
| PWM channel 1 input | A1 | Feed your second PWM source here. |
| I2C SDA | SDA (pin 2 on Leonardo header) | Connect to both DAC SDA pins. |
| I2C SCL | SCL (pin 3 on Leonardo header) | Connect to both DAC SCL pins. |
| DAC power | 5V (or 3.3V) | Match the DAC supply to the logic level. |
| Ground | GND | Tie all grounds together. |
| MCP4725 A0 address select | GND for first DAC (`0x60`), VCC for second (`0x61`) | Ensures unique I2C addresses. |

## Software Setup
1. Install the **Adafruit MCP4725** library from the Arduino Library Manager.
2. Open `pwm2dac.ino` in the Arduino IDE.
3. Select **Arduino Leonardo** as the board and the correct serial port.
4. Upload the sketch. Serial Monitor at 115200 baud is optional for diagnostics.

## Behavior
- Each loop iteration captures the high and low portions of the PWM waveform using `pulseIn()`.
- Duty cycle (0.0–1.0) is converted to a 12-bit value (0–4095) and pushed to the paired MCP4725 over I2C.
- If no PWM edges are detected within `kPulseTimeoutUs` (default 25 ms, ~40 Hz), the sketch logs a "waiting" message but keeps listening.

## Customization
- **Timeout**: Lower-frequency PWM sources may require increasing `kPulseTimeoutUs`.
- **Update rate**: Adjust the `delay(5)` at the end of `loop()` to trade I2C bandwidth for responsiveness.
- **Voltage range**: Power the MCP4725 boards with the reference voltage you need; the output range follows their supply.

## Troubleshooting
- If you see "Failed to find DAC" messages, verify wiring, power, and unique addresses.
- For noisy outputs, ensure the PWM inputs share a solid ground and that the PWM frequency remains stable.
- Use an oscilloscope or multimeter on the DAC outputs to confirm the analog level tracks the PWM duty cycle.
