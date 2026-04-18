#include <ESP32Servo.h>

Servo servos[8];

// Mapping
#define PINKY 0
#define RING 1
#define MIDDLE 2
#define INDEX 3
#define THUMB 4
#define WRIST 5
#define ELBOW 6
#define THUMB_ROT 7

int servoPins[8] = {13, 12, 14, 27, 26, 25, 33, 32};

float currentAngle[8];
float targetAngle[8];

String input = "";

bool moving = false;
unsigned long lastMoveTime = 0;

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 8; i++) {
    servos[i].attach(servoPins[i]);
    currentAngle[i] = 0;
    targetAngle[i] = 0;
    servos[i].write(0);
  }

  // Thumb rotation safe start
  currentAngle[THUMB_ROT] = 90;
  targetAngle[THUMB_ROT] = 90;
  servos[THUMB_ROT].write(90);

  Serial.println("Ready...");
}

void loop() {

  // 🔹 Read command
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') break;
    input += c;
    delay(2);
  }

  if (input.length() > 0) {

    // 🔥 Re-attach only if needed
    if (!servos[WRIST].attached()) servos[WRIST].attach(servoPins[WRIST]);
    if (!servos[THUMB_ROT].attached()) servos[THUMB_ROT].attach(servoPins[THUMB_ROT]);
    // ❌ Elbow NOT detached → always attached

    // ✋ UNGRAB
    if (input == "1") {
      setFingers(0);
      targetAngle[THUMB_ROT] = 90;
    }

    // ✊ GRAB
    else if (input == "2") {
      setFingers(180);
      targetAngle[THUMB_ROT] = 180;
    }

    // 🦾 Wrist
    else if (input == "w1") targetAngle[WRIST] = 0;
    else if (input == "w2") targetAngle[WRIST] = 90;
    else if (input == "w3") targetAngle[WRIST] = 180;

    // 💪 Elbow (ALWAYS HOLD)
    else if (input == "e1") targetAngle[ELBOW] = 0;
    else if (input == "e2") targetAngle[ELBOW] = 90;
    else if (input == "e3") targetAngle[ELBOW] = 180;

    // 👍 Thumb rotation
    else if (input == "t1") targetAngle[THUMB_ROT] = 90;
    else if (input == "t2") targetAngle[THUMB_ROT] = 180;

    input = "";
  }

  moving = false;

  // 🔹 Control loop
  for (int i = 0; i < 8; i++) {

    // 🐢 Smooth joints
    if (i == WRIST || i == ELBOW || i == THUMB_ROT) {

      int limitedTarget = targetAngle[i];

      if (i == THUMB_ROT) {
        limitedTarget = constrain(targetAngle[i], 90, 180);
      }

      if (abs(currentAngle[i] - limitedTarget) > 0.5) {

        moving = true;

        if (currentAngle[i] < limitedTarget) currentAngle[i] += 1;
        else currentAngle[i] -= 1;

        servos[i].write(currentAngle[i]);
      }
    }

    // ⚡ Instant fingers
    else {
      currentAngle[i] = targetAngle[i];
      servos[i].write(targetAngle[i]);
    }
  }

  // ⏱ Track movement
  if (moving) {
    lastMoveTime = millis();
  }

  // 🔋 Auto detach (ONLY wrist + thumb rotation)
  if (millis() - lastMoveTime > 2000) {
    servos[WRIST].detach();
    servos[THUMB_ROT].detach();
    // ❌ ELBOW NOT DETACHED → holds torque
  }

  delay(15);
}

// ✋ Finger control
void setFingers(int angle) {
  for (int i = 0; i <= THUMB; i++) {
    targetAngle[i] = angle;
  }
}