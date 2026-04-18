#include <ESP32Servo.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

Servo thumb, indexF, middle, ringF, pinky, wrist, elbow;
Servo thumbRotate;

String command = "";

// SAFE RANGE
const int THUMB_OPEN = 90;
const int THUMB_CLOSE = 170;

// POSITION TRACK
int elbowPos = 0;
int wristPos = 0;
int thumbRotPos = 90;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("PROSTHETIC_ARM");  // Bluetooth name

  thumb.attach(26);
  indexF.attach(27);
  middle.attach(14);
  ringF.attach(12);
  pinky.attach(13);
  wrist.attach(25);
  elbow.attach(33);
  thumbRotate.attach(32);

  openHand();

  thumbRotate.write(THUMB_OPEN);
  thumbRotPos = THUMB_OPEN;

  Serial.println("READY");
  SerialBT.println("READY");
}

void loop() {

  // ===== READ SERIAL MONITOR =====
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      if (command.length() > 0) {
        processCommand(command);
        command = "";
      }
    } else {
      command += c;
    }
  }

  // ===== READ BLUETOOTH =====
  while (SerialBT.available()) {
    char c = SerialBT.read();

    if (c == '\n' || c == '\r') {
      if (command.length() > 0) {
        processCommand(command);
        command = "";
      }
    } else {
      command += c;
    }
  }
}

// ===== SMOOTH FUNCTION =====
void smoothMove(Servo &servo, int &current, int target) {
  if (current < target) {
    for (int i = current; i <= target; i++) {
      servo.write(i);
      delay(10);
    }
  } else {
    for (int i = current; i >= target; i--) {
      servo.write(i);
      delay(10);
    }
  }
  current = target;
}

// ===== COMMAND PROCESS =====
void processCommand(String cmd) {

  cmd.trim();  // remove spaces

  Serial.print("CMD: ");
  Serial.println(cmd);

  SerialBT.print("CMD: ");
  SerialBT.println(cmd);

  // HAND
  if (cmd == "G") grab();
  else if (cmd == "R") openHand();
  else if (cmd == "T") tripodGrip();

  // ELBOW
  else if (cmd == "ER") smoothMove(elbow, elbowPos, 0);
  else if (cmd == "EH") smoothMove(elbow, elbowPos, 90);
  else if (cmd == "EF") smoothMove(elbow, elbowPos, 180);

  // WRIST
  else if (cmd == "WR") smoothMove(wrist, wristPos, 0);
  else if (cmd == "WH") smoothMove(wrist, wristPos, 90);
  else if (cmd == "WF") smoothMove(wrist, wristPos, 180);

  // THUMB
  else if (cmd == "TO") {
    if (thumbRotPos != THUMB_OPEN) {
      thumbRotate.write(THUMB_OPEN);
      thumbRotPos = THUMB_OPEN;
    }
  }

  else if (cmd == "TC") {
    if (thumbRotPos != THUMB_CLOSE) {
      thumbRotate.write(THUMB_CLOSE);
      thumbRotPos = THUMB_CLOSE;
    }
  }

  else {
    Serial.println("INVALID");
    SerialBT.println("INVALID");
  }
}

// ===== FUNCTIONS =====

void grab() {
  thumbRotate.write(THUMB_CLOSE);
  thumbRotPos = THUMB_CLOSE;

  thumb.write(180);
  indexF.write(180);
  middle.write(180);
  ringF.write(180);
  pinky.write(180);
}

void openHand() {
  thumb.write(0);
  indexF.write(0);
  middle.write(0);
  ringF.write(0);
  pinky.write(0);

  thumbRotate.write(THUMB_OPEN);
  thumbRotPos = THUMB_OPEN;
}

void tripodGrip() {
  thumbRotate.write(THUMB_CLOSE);
  thumbRotPos = THUMB_CLOSE;

  thumb.write(180);
  indexF.write(180);
  middle.write(180);

  ringF.write(0);
  pinky.write(0);
}