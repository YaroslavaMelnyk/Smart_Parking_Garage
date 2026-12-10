// Test 2: active buzzer
// Short beep once per second.
// Wiring: buzzer + (long leg) -> pin 12, buzzer - -> GND

void setup() {
  pinMode(12, OUTPUT);     // pin 12 (buzzer) is an output
}

void loop() {
  digitalWrite(12, HIGH);  // buzzer on
  delay(200);              // beep for 0.2 seconds
  digitalWrite(12, LOW);   // buzzer off
  delay(800);              // silence for 0.8 seconds
}
