#include <Servo.h>          // library for the servo (barrier)
#include <IRremote.hpp>     // library for the IR remote

// —— Which part is on which pin ——
const int RED_PIN    = 5;
const int GREEN_PIN  = 6;
const int BLUE_PIN   = 4;
const int BUZZER_PIN = 12;
const int TRIG_PIN   = 7;
const int ECHO_PIN   = 8;
const int SERVO_PIN  = 9;
const int IR_PIN     = 2;

const int OPEN_BUTTON = 0x40;   // the >|| button on the remote

Servo barrier;
bool barrierOpen = false;

// Turn the LED colours on/off
void setColor(bool red, bool green, bool blue) {
  digitalWrite(RED_PIN, red);
  digitalWrite(GREEN_PIN, green);
  digitalWrite(BLUE_PIN, blue);
}

// One short beep
void beep(int ms) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(ms);
  digitalWrite(BUZZER_PIN, LOW);
}

// Open or close the barrier
void toggleBarrier() {
  barrierOpen = !barrierOpen;
  barrier.write(barrierOpen ? 90 : 0);
}

// Measure the distance in cm (0 = nothing in front)
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  return duration * 0.0343 / 2;
}

void setup() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);
  barrier.attach(SERVO_PIN);
  barrier.write(0);               // barrier starts closed
  IrReceiver.begin(IR_PIN);
}

void loop() {
  // 0. Laptop (Node-RED): the letter «T» opens or closes the barrier
  if (Serial.available() > 0) {
    char command = Serial.read();
    if (command == 'T') {
      toggleBarrier();
    }
  }

  // 1. Remote: >|| opens or closes the barrier
  if (IrReceiver.decode()) {
    bool isRepeat = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
    if (!isRepeat && IrReceiver.decodedIRData.command == OPEN_BUTTON) {
      toggleBarrier();
    }
    IrReceiver.resume();
  }

  // 2. Measure the distance and send it to the laptop
  float distance = readDistance();
  Serial.println(distance);

  // 3. Light and sound depending on the distance
  digitalWrite(BUZZER_PIN, LOW);
  if (distance == 0 || distance > 25) {       // far away: green, quiet
    setColor(false, true, false);
    delay(100);
  } else if (distance > 15) {                 // 15-25 cm: green, slow beeps
    setColor(false, true, false);
    beep(50);
    delay(400);
  } else if (distance > 8) {                  // 8-15 cm: yellow, faster beeps
    setColor(true, true, false);
    beep(50);
    delay(200);
  } else if (distance > 4) {                  // 4-8 cm: red, fast beeps
    setColor(true, false, false);
    beep(50);
    delay(80);
  } else {                                    // closer than 4 cm: red, STOP!
    setColor(true, false, false);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
  }
}
