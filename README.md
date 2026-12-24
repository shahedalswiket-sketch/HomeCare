# HomeCare+

Arduino demonstrator for HomeCare+, a remote patient monitoring system. The patient asks for help with an infrared remote, and a motion sensor raises an alert when it detects movement.

University project for Software Engineering (CS 411), Imam Abdulrahman Bin Faisal University.

## What it does

- Shows the current state on a 16x2 LCD
- Detects motion, then lights the red LED and sounds the buzzer
- Shows the patient's request when a remote button is pressed
- Gives remote requests priority over motion alerts

| Remote button | Message |
|---|---|
| 1 | Need Water |
| 2 | Need Food |
| 3 | Medicine Time |
| 4 | Bathroom |
| 5 | I Feel Pain |
| 6 | Call Family |
| 7 | EMERGENCY! Need Help Now |
| 0 | Cancel and go back |

## Wiring (Arduino Uno)

| Part | Pin |
|---|---|
| PIR motion sensor (HC-SR501) | D2 |
| IR receiver | D11 |
| Buzzer | D8 |
| Red LED (with a 220 Ω resistor) | D7 |
| LCD 16x2 I2C | SDA to A4, SCL to A5 |

## Run it

1. In the Arduino IDE Library Manager, install **LiquidCrystal I2C** (Frank de Brabander) and **IRremote** (Armin Joachimsmeyer), version 4.x.
2. Open `HomeCare_Plus.ino`, select **Arduino Uno** and your port, then upload.
3. If the LCD stays blank, change its address in the code from `0x27` to `0x3F`.
4. If your remote sends different codes, open the Serial Monitor at 9600 baud, press each button and copy its code into `handleIR`.

This is a university prototype, not a medical device.
