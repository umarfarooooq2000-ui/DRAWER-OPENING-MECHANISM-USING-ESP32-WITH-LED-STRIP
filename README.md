## Important

Upload the firmware as `drawer.txt` or rename it to `drawer.ino` before opening it in the Arduino IDE.

# Drawer Opening Mechanism Using ESP32 with LED Strip

This project uses an ESP32 to control a 30-LED warm-orange WS2811 LED strip based on a magnetic drawer sensor. The system automatically turns the LEDs on when the drawer opens and off when it closes.

## Features

- ESP32-compatible magnetic sensor input
- 30-LED warm-orange WS2811 LED strip
- Open/close serial commands
- 25 ms software debounce
- Automatic startup LED test
- Automatic refresh to prevent LED state loss
- Built-in ESP32 LED status indicator

## Hardware Required

| Component | Quantity |
|---|---:|
| ESP32 development board | 1 |
| Magnetic reed switch | 1 |
| Magnet | 1 |
| WS2811 12V LED strip | 30 LEDs |
| 12V power supply | 1 |
| Logic-level power wiring | As required |
| Common ground | 1 |

## Wiring

| ESP32 Pin | Connection |
|---|---|
| GPIO 4 / D4 | Magnetic sensor signal |
| GND | Magnetic sensor ground |
| GPIO 13 / D13 | WS2811 DIN |
| GND | WS2811 ground |
| GPIO 2 | Built-in blue LED |

### Power Wiring

Connect the ESP32 and LED strip grounds together.

- WS2811 **+12V** → External 12V supply positive
- WS2811 **GND** → ESP32 GND and external supply negative
- WS2811 **DIN** → ESP32 GPIO 13
- ESP32 **5V/USB** → ESP32 power source

> Do not power the 30 LEDs directly from the ESP32 5V or 3.3V pin. Use an external 12V supply and add a 220–330 Ω resistor in series with the DIN wire. If possible, add a large capacitor across the LED strip power terminals.

## Magnetic Sensor Wiring

Connect the magnetic sensor between:

- ESP32 GPIO 4
- ESP32 GND

The sketch enables the ESP32 internal pull-up resistor, so no external pull-up resistor is required.

The current firmware considers the sensor to be open when `digitalRead(SENSOR_PIN)` returns `HIGH`.

## LED Behavior

| Drawer/Sensor State | LED Strip | Onboard LED | Serial Command |
|---|---|---|---|
| Open | Warm orange | ON | `*A#` |
| Closed | OFF | OFF | `*V#` |
| Startup | Warm orange for 2 seconds | ON | None |

## Serial Output

Serial communication uses:

- **Baud rate:** `9600`
- **Open command:** `*A#`
- **Close command:** `*V#`

Example:

```text
*A#
*V#
```

## Arduino IDE Setup

1. Install ESP32 board support.
2. Open `drawer.txt` in the Arduino IDE or rename it to `drawer.ino`.
3. Select your ESP32 board under **Tools → Board**.
4. Select the correct COM port under **Tools → Port**.
5. Click **Upload**.

## Operation

1. Mount the magnetic sensor and magnet on the drawer frame.
2. Close the drawer.
3. Move the magnet away from the sensor or open the drawer.
4. The warm-orange LEDs turn on and `*A#` is sent through serial.
5. Close the drawer.
6. The LEDs turn off and `*V#` is sent through serial.

## Default Pin Configuration

```cpp
#define SENSOR_PIN      4
#define LED_DATA_PIN    13
#define ONBOARD_LED     2
#define NUM_LEDS        30
```

## Notes

- The LED colors use **BRG byte order**, as specified for the WS2811 strip.
- The sensor state is checked continuously with a 25 ms debounce delay.
- During startup, the LED strip turns on for two seconds as a hardware test.
- Running the firmware on an ESP32 variant with a 160 MHz or 240 MHz CPU is not an issue because timing calculations use `getCpuFrequencyMhz()`.
- The WS2811 strip must share a ground with the ESP32.

## Troubleshooting

**LED strip does not turn on**

- Verify the 12V supply.
- Verify GPIO 13 is connected to DIN.
- Check that all grounds are connected.
- Confirm that the strip uses WS2811 LEDs.
- Check that the strip is powered in the correct direction.
- Reduce wire length or add a 220–330 Ω resistor to DIN.

**Drawer state appears reversed**

- Swap the relative position of the magnetic sensor and magnet.
- Alternatively, replace `LOW` and `HIGH` in the sensor checks.

**ESP32 resets or LEDs flicker**

- Use a separate, stable 12V supply.
- Connect the grounds together.
- Add a 1000 µF capacitor across the LED supply terminals.
- Verify that the ESP32 is supplied with adequate power.

