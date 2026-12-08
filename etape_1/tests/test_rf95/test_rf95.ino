#include <M5Stack.h>
#include <RH_RF95.h>

// Montage du croquis LoRaSpyM5 du labo.
RH_RF95 radio(5, 36);  // CS, DIO0
const float FREQUENCE_MHZ = 867.7;
bool radioPrete = false;

void setup() {
  M5.begin();
  M5.Power.begin();
  Serial.begin(115200);
  radioPrete = radio.init() && radio.setFrequency(FREQUENCE_MHZ)
               && radio.setModemConfig(RH_RF95::Bw125Cr45Sf128);
  if (radioPrete) {
    // SimpleWiNo utilise ce mot de synchronisation et son propre en-tête MAC.
    radio.setSyncWord(0x34);
    radio.setDisable_RH_RF95_HEADER(true);
    radio.setPromiscuous(true);
    Serial.println("RF95 OK. En ecoute.");
  } else {
    Serial.println("Erreur RF95. Verifier le module et les broches.");
  }
}

void loop() {
  if (!radioPrete) return;

  uint8_t paquet[RH_RF95_MAX_MESSAGE_LEN];
  uint8_t taille = sizeof(paquet);
  if (radio.recv(paquet, &taille)) {
    Serial.printf("RX %u octets : ", (unsigned)taille);
    for (uint8_t i = 0; i < taille; i++) {
      Serial.printf("%02X ", (unsigned)paquet[i]);
    }
    Serial.println();
  }
}
