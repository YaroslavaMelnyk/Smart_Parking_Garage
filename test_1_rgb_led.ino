// Test 1: RGB LED
// Turns on red, green and blue one after another, 1 second each.
// Wiring: red -> pin 5, green -> pin 6, blue -> pin 4 (each through a 220 ohm resistor), long leg -> GND

void setup() {
  pinMode(5, OUTPUT);   // pin 5 (red) is an output
  pinMode(6, OUTPUT);   // pin 6 (green)
  pinMode(4, OUTPUT);   // pin 4 (blue)
}

void loop() {
  digitalWrite(5, HIGH);  // turn red on
  delay(1000);            // wait 1 second
  digitalWrite(5, LOW);   // turn red off

  digitalWrite(6, HIGH);  // turn green on
  delay(1000);
  digitalWrite(6, LOW);

  digitalWrite(4, HIGH);  // turn blue on
  delay(1000);
  digitalWrite(4, LOW);
}
