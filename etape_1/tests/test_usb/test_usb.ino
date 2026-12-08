#include <Arduino.h>

void setup() {
  Serial.begin(115200);
}

void loop() {
  // Répond même si le moniteur série a été ouvert après le démarrage.
  if (Serial.available() && Serial.read() == 't') {
    Serial.println("M5Stack USB OK");
  }
}
