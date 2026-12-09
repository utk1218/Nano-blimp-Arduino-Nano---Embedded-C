**note this was a hobby project for me to get familiar with hardware**

A lightweight nano blimp controlled from a smartphone over Bluetooth (HC-05). 
An Arduino Nano receives single-character commands and drives two coreless DC motors 
with PWM through NPN transistor switching stages, which keeps motor current away from 
the Arduino pins.

Platform: Arduino Nano (ATmega328P), Embedded C/C++

Features
Real-time control from a smartphone over HC-05 Bluetooth
PWM speed control (10 speed levels plus step up and down)
Forward and reverse using two motors mounted in opposite directions
Interlock so both motors never run at the same time
Compact power setup with a TP4056 charging module

Hardware
Arduino Nano
HC-05 Bluetooth module
2 x coreless DC motors
2 x NPN transistors (for example 2N2222 or BC547)
2 x 1k ohm resistors (transistor base)
2 x flyback diodes (for example 1N4148 or 1N5819)
Resistors for the HC-05 RX voltage divider (1k and 2k)
1S LiPo cell
TP4056 charging module
A 5V supply path for the Nano and HC-05
