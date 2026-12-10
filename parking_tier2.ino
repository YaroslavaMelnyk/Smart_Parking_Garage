/*
  Smart Parking Garage - Arduino part (Tier 2)
  --------------------------------------------
  Inputs : HC-SR04 ultrasonic sensor (distance to the car)
           LDR light sensor on A0 (light in the garage)
           IR remote (open / close the barrier)
  Outputs: RGB LED (green / yellow / red zone), active buzzer, servo barrier

  Messages Arduino -> Node-RED (one line every 200 ms):
      D:<distance cm>;L:<light raw 0-1023>;B:<barrier 0/1>
      example:  D:12.4;L:512;B:0
  Commands Node-RED -> Arduino (one line each, ending with a newline):
      T        open / close the barrier
      S:<cm>   set the STOP distance (start of the red zone), e.g. S:8
      W:<cm>   set the WARNING distance (start of the yellow zone), e.g. W:15
      M:1      mute the buzzer      M:0  sound on
*/

#include <Servo.h>          // library for the servo (barrier)
#include <IRremote.hpp>     // library for the IR remote

// ----- Pins -----
const int RED_PIN    = 5;
const int GREEN_PIN  = 6;
const int BLUE_PIN   = 4;
const int BUZZER_PIN = 12;
const int TRIG_PIN   = 7;
const int ECHO_PIN   = 8;
const int SERVO_PIN  = 9;
const int IR_PIN     = 2;
const int LIGHT_PIN  = A0;

// ----- Fixed settings -----
const int OPEN_BUTTON   = 0x40;   // the >|| button on the remote
const int EMPTY_CM      = 25;     // further than this = garage is empty
const int TOO_CLOSE_CM  = 4;      // closer than this = continuous beep

// ----- Settings that Node-RED can change -----
int stopCm  = 8;                  // red zone starts here
int warnCm  = 15;                 // yellow zone starts here
bool muted  = false;              // buzzer on / off

// ----- Timing (millis instead of delay) -----
const unsigned long MEASURE_INTERVAL = 100;   // measure every 100 ms
const unsigned long SEND_INTERVAL    = 200;   // send to Node-RED every 200 ms
const unsigned long BEEP_LENGTH      = 50;    // one beep lasts 50 ms
unsigned long lastMeasure = 0;
unsigned long lastSend    = 0;
unsigned long lastBeep    = 0;

// ----- Current state -----
Servo barrier;
bool barrierOpen = false;
float distance   = 0;             // last measured distance in cm (0 = nothing seen)
int lightRaw     = 0;             // last light value 0..1023
String command   = "";            // characters received from Node-RED so far


// ===== Small helper functions =====

// Turn the LED colours on/off
void setColor(bool red, bool green, bool blue) {
  digitalWrite(RED_PIN, red);
  digitalWrite(GREEN_PIN, green);
  digitalWrite(BLUE_PIN, blue);
}

// Open or close the barrier
void toggleBarrier() {
  barrierOpen = !barrierOpen;
  barrier.write(barrierOpen ? 90 : 0);
}

// Measure the distance in cm (0 = no echo, nothing in front)
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);          // send a 10 microsecond ultrasonic "ping"
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);   // wait max 25 ms for the echo
  return duration * 0.0343 / 2;          // speed of sound, there and back
}


// ===== Inputs =====

// Read both sensors every MEASURE_INTERVAL ms
void readSensors() {
  if (millis() - lastMeasure < MEASURE_INTERVAL) return;
  lastMeasure = millis();
  distance = readDistance();
  lightRaw = analogRead(LIGHT_PIN);      // 10-bit ADC: 0 V -> 0, 5 V -> 1023
}

// IR remote: >|| opens or closes the barrier
void handleRemote() {
  if (!IrReceiver.decode()) return;
  bool isRepeat = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
  if (!isRepeat && IrReceiver.decodedIRData.command == OPEN_BUTTON) {
    toggleBarrier();
  }
  IrReceiver.resume();
}

// Collect characters from Node-RED until a newline, then run the command
void handleSerial() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (command.length() > 0) {
        processCommand(command);
        command = "";
      }
    } else if (command.length() < 20) {
      command += c;
    }
  }
}

// Check one command and apply it; unknown or invalid commands are ignored
void processCommand(String cmd) {
  if (cmd == "T") {
    toggleBarrier();
  } else if (cmd.startsWith("S:")) {
    int value = cmd.substring(2).toInt();
    if (value >= TOO_CLOSE_CM && value < warnCm) stopCm = value;
  } else if (cmd.startsWith("W:")) {
    int value = cmd.substring(2).toInt();
    if (value > stopCm && value <= EMPTY_CM) warnCm = value;
  } else if (cmd == "M:1") {
    muted = true;
  } else if (cmd == "M:0") {
    muted = false;
  }
}


// ===== Outputs =====

// Choose colour and beep speed from the distance
void updateFeedback() {
  unsigned long beepInterval = 0;        // 0 = no beeping

  if (distance == 0 || distance > EMPTY_CM) {      // garage empty
    setColor(false, true, false);
  } else if (distance > warnCm) {                  // far: green, slow beeps
    setColor(false, true, false);
    beepInterval = 600;
  } else if (distance > stopCm) {                  // closer: yellow, faster
    setColor(true, true, false);
    beepInterval = 250;
  } else if (distance > TOO_CLOSE_CM) {            // stop zone: red, fast
    setColor(true, false, false);
    beepInterval = 100;
  } else {                                         // too close: red, continuous
    setColor(true, false, false);
    digitalWrite(BUZZER_PIN, muted ? LOW : HIGH);
    return;
  }

  // Non-blocking beep: buzzer is on for BEEP_LENGTH ms at the start of every interval
  if (muted || beepInterval == 0) {
    digitalWrite(BUZZER_PIN, LOW);
    return;
  }
  if (millis() - lastBeep >= beepInterval) lastBeep = millis();
  digitalWrite(BUZZER_PIN, (millis() - lastBeep < BEEP_LENGTH) ? HIGH : LOW);
}

// Send one data line to Node-RED every SEND_INTERVAL ms
void sendData() {
  if (millis() - lastSend < SEND_INTERVAL) return;
  lastSend = millis();
  Serial.print("D:");
  Serial.print(distance, 1);
  Serial.print(";L:");
  Serial.print(lightRaw);
  Serial.print(";B:");
  Serial.println(barrierOpen ? 1 : 0);
}


// ===== Arduino setup and loop =====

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

// loop() only calls small functions, none of them waits with delay()
void loop() {
  handleSerial();      // commands from Node-RED
  handleRemote();      // IR remote
  readSensors();       // distance + light
  updateFeedback();    // LED + buzzer
  sendData();          // data to Node-RED
}