// Test 5: IR receiver + remote
// Prints the code of every button pressed on the remote (9600 baud).
// The >|| button gives code 0x40, which is used to open the barrier.
// Wiring: Y (signal) -> pin 2, R -> 5V, G -> GND

#include <IRremote.hpp>      // library for IR remotes

const int IR_PIN = 2;        // receiver signal (Y) is on pin 2

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN);  // start listening to the remote
  Serial.println("Press buttons on the remote...");
}

void loop() {
  if (IrReceiver.decode()) {                                // a button signal arrived
    Serial.print("Button code: 0x");
    Serial.println(IrReceiver.decodedIRData.command, HEX);  // print the button's code
    IrReceiver.resume();                                    // get ready for the next press
  }
}
