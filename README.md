# ESP32 Temperature Monitor

A temperature monitor with an over-temperature alarm, built and tested in the [Wokwi](https://wokwi.com) ESP32 simulator.

**Live simulation:** <img width="2530" height="1291" alt="image" src="https://github.com/user-attachments/assets/e24d58c7-4fa4-47d1-846f-72290836b800" />

![Temperature monitor in the alarm state](alarm.png)

## What it does

Tap the button to start monitoring. The ESP32 reads the temperature every 2 seconds and shows it on an OLED screen. At 30 °C or more, it switches to an alarm state and the LED blinks fast. Tap again to stop.

| State | LED | Screen | What changes the state |
|---|---|---|---|
| Idle | Off | `IDLE` | Tap: go to Monitoring |
| Monitoring | Blinks every 500 ms | Temperature | 30 °C or more: go to Alarm. Tap: go to Idle |
| Alarm | Blinks every 100 ms | `ALARM! TOO HOT` and temperature | Below 30 °C: go to Monitoring. Tap: go to Idle |

## How it works

- **State machine:** an `enum` holds the current state, so the program is always in exactly one of the three.
- **Interrupt:** a tap triggers a short interrupt routine that only sets a flag. `loop()` does the rest.
- **Debouncing:** extra button signals within 200 ms of a tap are ignored.
- **Non-blocking timing:** the LED and the sensor each have their own `millis()` timer, so nothing waits on `delay()`.
- **Error handling:** a failed sensor reading shows `SENSOR ERROR` on the screen.

## Wiring

| Part | Part pin | ESP32 pin |
|---|---|---|
| LED (through a 220 Ω resistor) | Anode | 4 |
| LED | Cathode | GND |
| Pushbutton | One side | 18 (internal pull-up) |
| Pushbutton | Other side | GND |
| DHT22 sensor | VCC / SDA / GND | 3V3 / 19 / GND |
| SSD1306 OLED screen | VCC / GND / SDA / SCL | 3V3 / GND / 21 / 22 |

## Run it

1. Open the live simulation link above and press play.
2. Tap the button to start monitoring.
3. Click the DHT22 and raise the temperature above 30 °C to set off the alarm.

## Files

- `sketch.ino`: the program, written in Arduino C/C++
- `diagram.json`: the Wokwi circuit
- `libraries.txt`: the libraries used

## Possible improvements

- Turn the alarm off at a lower temperature than it turns on, so it doesn't flicker near 30 °C
- Build it on a real ESP32 board
