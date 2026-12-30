# My Arduino RC car

A 4WD robot car built around an Arduino Uno.

![Wiring](media/wiring.jpg)

[Demo video](media/demo.mp4)

## Parts

- Arduino Uno R3: runs the code
- 4WD chassis with gear motors and wheels
- L298N motor driver: controls motor direction and speed
- Two 18650 cells (2000 mAh) and a holder
- HC-SR04 ultrasonic sensor and bracket: measures distance ahead
- Two infrared obstacle sensors: detect close objects
- HC-05 Bluetooth module: phone control
- Jumper wires

## How to assemble it

- Fix the four motors to the chassis and push on the wheels.
- Mount the Uno and L298N.
- With the battery disconnected, wire each side’s motors to one L298N output.
- Connect battery positive to the 12V (VM) terminal and negative to GND. Join that GND to the Arduino’s GND.
- Connect the L298N control pins to the Uno, matching the pin numbers in your code.
- Lift the wheels off the table, upload the code and test each direction.
- Add the sensors and Bluetooth one at a time, testing after each.

## Cautions and limits for beginners

- Two cells in series give about 7.4 V, or 8.4 V when full. Use a Li-ion charger, never short or reverse cells, and don’t use damaged ones.
- The L298N loses roughly 2 V and can get warm, so motors run below battery voltage.
- The HC-05 RX pin needs a voltage divider from the Uno’s 5 V transmit pin.
- Disconnect the HC-05 from pins 0 and 1, if used, while uploading.
- Ultrasonic sensors can miss soft or angled surfaces. Infrared sensors are affected by sunlight and dark objects.

## Code and wiring

Example sketch: `rc_car/rc_car.ino`. Pins: ENA 5, IN1 7, IN2 8, ENB 6, IN3 9, IN4 10, HC-05 RX/TX 2/3, TRIG 11, ECHO 12. Check them against your build before uploading.


## Control it from your phone

1. Power the car with its wheels off the table, then pair the HC-05 in Android Bluetooth settings (PIN is usually 1234 or 0000).
2. Open Serial Bluetooth Terminal, go to Devices, choose the Bluetooth Classic tab, select HC-05 and connect.
3. Send F (forward), B (reverse), L (left), R (right) or S (stop).
4. Long-press the M buttons at the bottom to save each letter as a one-tap control.
5. Always send S to stop. The example sketch keeps driving if the phone disconnects, so keep the power switch within reach.
