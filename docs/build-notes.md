# Build and wiring notes

## Car hardware

The car has a four-wheel chassis, an ESP8266-WROOM board, and two L293D ICs hand-soldered onto a zero PCB. Two 18650 cells power the car. The supplied photos do not establish the cells' series/parallel arrangement, regulator, protection circuit, L293D enable wiring, or motor supply voltage; verify these on the actual assembly before reproducing it. Do not feed an unregulated battery voltage into a 3.3 V ESP8266 rail.

The sketch defines eight motor direction outputs:

| Wheel | First input | Second input |
| --- | --- | --- |
| Front right | D5 | D4 |
| Front left | D6 | D7 |
| Back right | D0 | D1 |
| Back left | D2 | D3 |

The logic table in the firmware maps HIGH/LOW pairs to wheel rotation. Physical forward direction depends on how each motor's two wires were connected.

## Wearable transmitter

The glove mounts an ESP8266-WROOM board and MPU6050 and runs from one 18650 cell. Contact points at the index finger and thumb close the D5 enable input. A defined LOW when open is required because the sketch configures D5 as `INPUT`. The MPU6050 uses I²C through `Wire.begin()`; confirm SDA/SCL for the chosen ESP8266 board and ensure all sensor and input levels are 3.3 V compatible.

The transmitter sends `ax` and `ay` as two `int16_t` values every 50 ms while the contacts are closed. It uses ESP-NOW peer channel 1 and a receiver station MAC configured in the transmitter sketch. Both boards should use a compatible ESP8266 Arduino core and radio channel. No router or cloud account is required.

## Gesture mapping

The receiver applies a ±10,000 raw-accelerometer threshold:

| X (ax) | Y (ay) | Motion |
| --- | --- | --- |
| Less than −10,000 | Between −10,000 and +10,000 | Forward |
| Greater than +10,000 | Between −10,000 and +10,000 | Backward |
| Between thresholds | Less than −10,000 | Left |
| Between thresholds | Greater than +10,000 | Right |
| Less than −10,000 | Less than −10,000 | Forward left |
| Less than −10,000 | Greater than +10,000 | Forward right |
| Greater than +10,000 | Less than −10,000 | Backward left |
| Greater than +10,000 | Greater than +10,000 | Backward right |
| Between thresholds | Between thresholds | Stop |

On boot, motor inputs are driven LOW. A receiver packet with the wrong payload size is ignored. When no valid packet arrives for more than 50 ms, the car stops. Opening the finger contacts stops new transmissions, which activates this timeout; there is no dedicated stop packet.

The uploaded source was adjusted for publication: four C/C++ chained comparisons were written as explicit range checks, the receiver checks packet length before copying, a self-referential debug string was corrected, and the original receiver MAC was replaced by a setup placeholder. The movement cases and original 50 ms timing are retained. Hardware operation of these changes has not been retested.

## Photos

- [Car top](../images/car-top.jpg): zero PCB, ESP8266, both L293D chips, and four-wheel chassis.
- [Car side](../images/car-side.jpg): complete car and motor wiring.
- [Glove top](../images/glove-top.jpg): MPU6050 and ESP8266 placement.
- [Glove side](../images/glove-side.jpg): electronics and glove fit.
- [Glove back](../images/glove-back.jpg): finger contact arrangement.
