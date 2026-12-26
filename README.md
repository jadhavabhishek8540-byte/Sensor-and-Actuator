# Adaptive Traffic Signal Control System Based on Vehicle Density

An Arduino Uno reads one ultrasonic sensor and changes the green time of one traffic light to match how long the vehicle queue is.

## How it works

The HC-SR04 sits at the far end of the lane, facing the stop line. As the queue grows, the last vehicle gets closer to the sensor.

| Distance to last vehicle | Density | Green time |
|---|---|---|
| 100 cm or less | High | 15 s |
| 101 to 200 cm | Medium | 10 s |
| More than 200 cm, or no echo | Low | 5 s |

Yellow lasts 2 s and red lasts 5 s. The sensor is read every 500 ms using `millis()`, so reading it does not pause the signal timing.

## Components

- Arduino Uno
- HC-SR04 ultrasonic sensor
- Red, yellow and green LEDs
- 3 x 220 ohm resistors
- Jumper wires

## Wiring

![Wiring diagram](circuit/wiring_diagram.png)

| Part | Arduino pin |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| HC-SR04 GND | GND |
| Red LED (via 220 ohm) | D2 |
| Yellow LED (via 220 ohm) | D3 |
| Green LED (via 220 ohm) | D4 |
| All LED cathodes (short leg) | GND |

## How to run (Wokwi simulator)

1. Open https://wokwi.com and create a new Arduino Uno project.
2. Replace `sketch.ino` with the contents of `code/sensor_actuator.ino`.
3. Replace `diagram.json` with the contents of `circuit/diagram.json`.
4. Press the play button and open the Serial Monitor.
5. Click the sensor and move the distance slider (for example 50, 150 and 300 cm).

A new distance takes effect at the start of the next green.

## Design decisions

- One lane and one signal, to meet the "one sensor, one output" brief.
- Green time is fixed when green starts, so it does not jump while running.
- Distances are scaled for a demo, not for a real road.

## Limitations

A single ultrasonic sensor estimates queue length only. It does not count vehicles. A real system would need longer-range sensors or cameras on every approach.
