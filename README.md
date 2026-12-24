# Fall Detection Alert System

A fall detector built with an **Arduino Uno** and an **MPU6050 accelerometer**. When it detects a fall, it sounds a buzzer and blinks an LED.

Built for **UpStartInterns, Embedded Systems & IoT, Task 01: Sensor and actuator**. Simulated in Wokwi using PlatformIO in VS Code.

**Author:** Mitnala Sree Harshini

## What it does

- **Sensor:** the MPU6050 is read every 20 ms (50 times a second) over I2C.
- **Output:** a buzzer and an LED respond to the reading. If a fall is detected, the buzzer sounds and the LED blinks for 5 seconds.

## How it works

A real fall has two stages, and the code checks for both, in order:

1. **Free-fall:** the total acceleration drops close to zero (below 0.5 g).
2. **Impact:** within a short time window, acceleration spikes (above 1.8 g).

If both happen in that order, the alarm fires. If free-fall is seen but no impact follows, the system quietly goes back to normal. This stops ordinary movement from setting off false alarms.

The program is a small state machine with three states:

```
IDLE  --(g < 0.5)-->  FREEFALL  --(g > 1.8 within window)-->  ALARM  --(5 s)-->  IDLE
                          |
                          +--(no impact, window expires)-->  IDLE
```

It uses `millis()` for timing instead of `delay()`, so the sensor keeps being read while the alarm blinks.

## Hardware

| Component | Role |
|---|---|
| Arduino Uno | Microcontroller |
| MPU6050 | Sensor: reads 3-axis acceleration over I2C |
| Buzzer | Output: alarm sound |
| LED + 220 ohm resistor | Output: blinking alarm light |

## Wiring

![Wiring diagram](wiring-diagram.png)

| From | To |
|---|---|
| MPU6050 VCC | Uno 5V |
| MPU6050 GND | Uno GND |
| MPU6050 SDA | Uno A4 |
| MPU6050 SCL | Uno A5 |
| Buzzer pin 1 (-) | Uno GND |
| Buzzer pin 2 (+) | Uno D8 |
| LED anode | Uno D9 |
| LED cathode | 220 ohm resistor, then Uno GND |

The MPU6050 pins XDA, XCL, AD0 and INT are not connected.

## Demo

![Alarm demo](demo-alarm.png)

## Settings

These constants are at the top of `src/main.cpp`:

| Setting | Value | Meaning |
|---|---|---|
| `FREEFALL_G` | 0.5 | Below this, the board is considered falling |
| `IMPACT_G` | 1.8 | Above this, an impact is detected |
| `WINDOW_MS` | 5000 | Time allowed between free-fall and impact |
| `ALARM_MS` | 5000 | How long the alarm runs |
| `BLINK_MS` | 250 | LED blink speed |
| `SAMPLE_MS` | 20 | Sensor read interval |

The values are tuned for the Wokwi simulator, where each acceleration slider goes up to about 2 g. For real hardware, raise `IMPACT_G` to about 2.5 to 3 and shorten `WINDOW_MS` to around 500.

## How to run

1. Open the project in VS Code with the **PlatformIO** and **Wokwi** extensions installed.
2. Build with PlatformIO (the checkmark button in the bottom bar).
3. Press **F1** and choose **Wokwi: Start Simulator**.
4. Click the MPU6050 in the simulator and set the **X, Y and Z** acceleration sliders to 0 (free-fall). The Serial Monitor prints `Free-fall detected...`.
5. Drag the **Z** slider to its maximum (impact). The Serial Monitor prints `FALL DETECTED!`, the buzzer sounds and the LED blinks for 5 seconds, then it prints `Alarm cleared`.

To see the false-alarm protection, set the sliders to 0 and leave them there. After the window expires, the Serial Monitor prints `No impact, back to normal` and no alarm sounds.

## Project structure

```
src/main.cpp        Arduino code
diagram.json        Wokwi circuit
wokwi.toml          Wokwi configuration
platformio.ini      PlatformIO configuration
wiring-diagram.png  Wiring diagram
demo-alarm.png      Simulation screenshot
```

## Possible improvements

- Add a cancel button so a person can stop a false alarm.
- Send an alert over Wi-Fi or Bluetooth using an ESP32.
- Use the gyroscope data to also detect body orientation after a fall.

**Author:** Mitnala Sree Harshini
**LinkedIn:** [Mitnala Sree Harshini](https://www.linkedin.com/in/your-profile/)
