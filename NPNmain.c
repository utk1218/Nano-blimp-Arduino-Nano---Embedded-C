/*
 * Bluetooth Controlled Nano Blimp
 * Board : Arduino Nano | HC-05 | 2 coreless DC motors via NPN transistors (PWM)
 *
 * Motor 1 (D5) = forward, Motor 2 (D6) = reverse
 * HC-05 TXD -> D2, HC-05 RXD -> D3 (through voltage divider)
 *
 * Commands: F forward, B reverse, S stop, 0-9 speed, + / - speed step
 */

#include <SoftwareSerial.h>

const uint8_t BT_RX_PIN = 2;
const uint8_t BT_TX_PIN = 3;
const uint8_t FWD_PIN   = 5;
const uint8_t REV_PIN   = 6;

const long     BT_BAUD       = 9600;
const uint8_t  SPEED_STEP    = 25;
const uint8_t  START_SPEED   = 150;
const uint8_t  RAMP_STEP     = 15;
const uint16_t RAMP_INTERVAL = 10;
const uint16_t FAILSAFE_MS   = 0;   // 0 = disabled

enum Direction { STOPPED, FORWARD, REVERSE };

SoftwareSerial bt(BT_RX_PIN, BT_TX_PIN);

Direction direction    = STOPPED;
uint8_t   speedSetting = START_SPEED;
uint8_t   fwdPwm = 0;
uint8_t   revPwm = 0;
unsigned long lastRamp = 0;
unsigned long lastCommand = 0;

uint8_t approach(uint8_t current, uint8_t target) {
  if (current < target) {
    return (target - current > RAMP_STEP) ? current + RAMP_STEP : target;
  }
  if (current > target) {
    return (current - target > RAMP_STEP) ? current - RAMP_STEP : target;
  }
  return current;
}

void updateMotors() {
  uint8_t fwdTarget = (direction == FORWARD) ? speedSetting : 0;
  uint8_t revTarget = (direction == REVERSE) ? speedSetting : 0;

  if (direction == FORWARD && revPwm > 0) fwdTarget = 0;
  if (direction == REVERSE && fwdPwm > 0) revTarget = 0;

  fwdPwm = approach(fwdPwm, fwdTarget);
  revPwm = approach(revPwm, revTarget);

  analogWrite(FWD_PIN, fwdPwm);
  analogWrite(REV_PIN, revPwm);
}

void stopNow() {
  direction = STOPPED;
  fwdPwm = 0;
  revPwm = 0;
  analogWrite(FWD_PIN, 0);
  analogWrite(REV_PIN, 0);
}

void reply(const char *msg) {
  bt.println(msg);
  Serial.println(msg);
}

void handleCommand(char c) {
  lastCommand = millis();

  switch (c) {
    case 'F': case 'f':
      direction = FORWARD;
      reply("Forward");
      break;

    case 'B': case 'b':
      direction = REVERSE;
      reply("Reverse");
      break;

    case 'S': case 's':
      stopNow();
      reply("Stop");
      break;

    case '+':
      speedSetting = (speedSetting > 255 - SPEED_STEP) ? 255 : speedSetting + SPEED_STEP;
      bt.print("Speed: "); bt.println(speedSetting);
      break;

    case '-':
      speedSetting = (speedSetting < SPEED_STEP) ? 0 : speedSetting - SPEED_STEP;
      bt.print("Speed: "); bt.println(speedSetting);
      break;

    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
      speedSetting = map(c - '0', 0, 9, 0, 255);
      bt.print("Speed: "); bt.println(speedSetting);
      break;

    default:
      break;
  }
}

void setup() {
  pinMode(FWD_PIN, OUTPUT);
  pinMode(REV_PIN, OUTPUT);
  stopNow();

  Serial.begin(9600);
  bt.begin(BT_BAUD);
  reply("Nano Blimp ready");
}

void loop() {
  while (bt.available()) {
    handleCommand((char)bt.read());
  }

  if (FAILSAFE_MS > 0 && direction != STOPPED &&
      millis() - lastCommand > FAILSAFE_MS) {
    stopNow();
    reply("Failsafe stop");
  }

  if (millis() - lastRamp >= RAMP_INTERVAL) {
    lastRamp = millis();
    updateMotors();
  }
}