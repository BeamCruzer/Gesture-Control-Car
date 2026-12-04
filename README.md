# Gesture Control Car

A four-wheel car controlled by hand tilt. An MPU6050 on the wearable transmitter measures acceleration along two axes, and two ESP8266 boards exchange gesture packets using ESP-NOW. The car moves only while the index-finger and thumb contacts are touching. Separating the contacts stops transmission, and the receiver stops the motors when packets time out.

| Car | Wearable transmitter |
| --- | --- |
| ![Four-wheel gesture control car with hand-soldered zero PCB](images/car-side.jpg) | ![Gesture glove with ESP8266 and MPU6050](images/glove-top.jpg) |

## How it works

The transmitter reads the MPU6050 every 50 ms. When the finger contacts close, its ESP8266 sends the X and Y acceleration values to the car over ESP-NOW. The receiver compares each axis against ±10,000 and selects forward, backward, left, right, or a diagonal turn. Two L293D motor driver ICs on a hand-soldered **zero PCB** drive the four wheels. If no packet arrives for more than 50 ms, the receiver sets all eight motor-control lines low.

| Part | Car | Glove transmitter |
| --- | --- | --- |
| Controller | ESP8266-WROOM board | ESP8266-WROOM board |
| Power | Two 18650 cells | One 18650 cell |
| Interface | Two L293D ICs for four motors | MPU6050 accelerometer, index/thumb contact switch |
| Radio | ESP-NOW receiver | ESP-NOW sender |

![Car from above showing the zero PCB, ESP8266 and two L293D ICs](images/car-top.jpg)

### Contact switch

One contact is positioned at the index finger and the other at the thumb. Touching them together acts as the movement enable switch. The transmitter reads this switch on **D5** and sends motion packets only while the input is HIGH. Keep the input at a defined LOW level when the contacts are open; the sketch uses `INPUT`, not the internal pull-up. The switch and sensor must use ESP8266-safe 3.3 V logic.

| Contacts open | Contacts closed |
| --- | --- |
| No new motion packets; the car stops after the receiver timeout | Hand tilt is transmitted and mapped to motor movement |

![Contact points on the palm side of the glove](images/glove-back.jpg)

## Firmware and pin map

The [car sketch](firmware/car/Gesture_Control_Car.ino) and [transmitter sketch](firmware/transmitter/Gesture_Control_Car_Transmitter.ino) are Arduino sketches for ESP8266. The receiver expects a packet containing two signed 16-bit values (`xAxisValue` and `yAxisValue`). The transmitter sends the MPU6050's `ax` and `ay` measurements without an Internet connection.

| Motor driver input | ESP8266 pin | Motor driver input | ESP8266 pin |
| --- | --- | --- | --- |
| Front right 1 / 2 | D5 / D4 | Front left 1 / 2 | D6 / D7 |
| Back right 1 / 2 | D0 / D1 | Back left 1 / 2 | D2 / D3 |

The transmitter uses **D5** for the finger-contact input. Its MPU6050 communicates over I²C using the selected ESP8266 board's `Wire.begin()` defaults. The code implements straight and diagonal movements by setting the appropriate motor inputs; diagonal turns stop the motors on one side.

### Upload and configure

1. Install the ESP8266 Arduino core and an `MPU6050.h` library compatible with `initialize()`, `testConnection()`, and `getMotion6()`. The sketches also use the core's `ESP8266WiFi.h`, `espnow.h`, and `Wire.h`.
2. Upload the car sketch first. Obtain the car ESP8266 **station MAC address** (for example by printing `WiFi.macAddress()` with `WiFi.mode(WIFI_STA)` in a temporary sketch).
3. Replace the all-zero `receiverMacAddress` placeholder in the transmitter sketch with that station MAC and upload the transmitter sketch.
4. Connect the MPU6050, contact switch, and motor drivers according to the pin map. Confirm the logic supply, motor supply, battery protection, and common ground for the actual hardware before powering the motors. The Drive materials contain photos and code, but no complete power schematic or battery wiring diagram.
5. Open Serial Monitor at **115200 baud** to inspect sensor values and ESP-NOW delivery messages. Test with wheels lifted before driving on the floor.

The code keeps the original 50 ms transmit interval and 50 ms signal-loss timeout. Because those timings are equal, occasional radio or scheduling delay may briefly stop the car. The threshold values and timeout can be tuned for a particular mounting angle and radio environment.

## Build photos

| Car side | Glove side | Glove contact side |
| --- | --- | --- |
| ![Side view of the four-wheel car](images/car-side.jpg) | ![Wearable controller electronics on the glove](images/glove-side.jpg) | ![Index and thumb contact points](images/glove-back.jpg) |

See [build and wiring notes](docs/build-notes.md) for the complete movement table, code notes, and photo index.

## Repository contents

| Path | Contents |
| --- | --- |
| [`firmware/car/`](firmware/car/) | ESP-NOW receiver and motor-control sketch |
| [`firmware/transmitter/`](firmware/transmitter/) | MPU6050 and contact-switch transmitter sketch |
| [`images/`](images/) | Five project photos |
| [`docs/build-notes.md`](docs/build-notes.md) | Pin map, gesture behavior, and assembly notes |

## License

This project is available under the [MIT License](LICENSE).

## Star this project

If you like this project, please consider giving the repository a ⭐ on GitHub.
