// Test 4: SG90 servo (barrier)
// Moves between 0 and 90 degrees every 1.5 seconds.
// Wiring: orange -> pin 9, red -> 5V, brown -> GND

#include <Servo.h>          // built-in library for servo motors

Servo barrier;              // our servo is called "barrier"

void setup() {
  barrier.attach(9);        // servo signal wire is on pin 9
}

void loop() {
  barrier.write(0);         // move to 0 degrees (closed)
  delay(1500);              // wait 1.5 seconds
  barrier.write(90);        // move to 90 degrees (open)
  delay(1500);
}
