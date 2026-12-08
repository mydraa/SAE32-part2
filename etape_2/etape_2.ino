#include <Arduino.h>
#include <M5Stack.h>
#include <SimpleWiNo.h>
#include <string.h>

const uint16_t ADRESSE_NOEUD = 0x0001;  // Changer pour chaque carte.
const uint16_t ADRESSE_RELAIS = 0x0002; // Carte B dans la démonstration.
const uint16_t DIFFUSION_MAC = 0xFFFF;
const uint16_t PAN = 0x0032;
const uint16_t GROUPE = 0x1234;
const uint8_t TAILLE_ENTETE = 2;
const int LIGNE_ENVOI = 111;
const int LIGNE_RECEPTION = 171;

SimpleWiNo wino;

void preparerEcran() {
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setTextColor(CYAN, BLACK);
  M5.Lcd.setCursor(12, 12);
  M5.Lcd.print("ETAPE 2 - RELAIS");

  M5.Lcd.setTextColor(WHITE, BLACK);
  M5.Lcd.setCursor(12, 42);
  M5.Lcd.printf("Noeud %04X  Groupe %04X", (unsigned)ADRESSE_NOEUD, (unsigned)GROUPE);
  M5.Lcd.setCursor(12, 66);
  M5.Lcd.print(ADRESSE_NOEUD == ADRESSE_RELAIS ? "Relais actif" : "Taper e pour envoyer");
  M5.Lcd.setCursor(12, 91);
  M5.Lcd.print("Dernier envoi ou relais");
  M5.Lcd.setCursor(12, LIGNE_ENVOI);
  M5.Lcd.print("-");
  M5.Lcd.setCursor(12, 151);
  M5.Lcd.print("Dernier message recu");
  M5.Lcd.setCursor(12, LIGNE_RECEPTION);
  M5.Lcd.print("-");
}

void afficherMessage(int ligne, const uint8_t* message, uint8_t taille) {
  // Le RF95 et l'ecran partagent le bus SPI.
  wino.sleep();
  M5.Lcd.fillRect(0, ligne, M5.Lcd.width(), 48, BLACK);
  M5.Lcd.setCursor(12, ligne);
  for (uint8_t i = 0; i < taille; i++) {
    uint8_t octet = message[i];
    M5.Lcd.write(octet >= 32 && octet <= 126 ? octet : '.');
  }
  wino.wake();
}

void envoyerBonjour() {
  const char texte[] = "Bonjour";
  const uint8_t tailleTexte = sizeof(texte) - 1;
  uint8_t paquet[TAILLE_ENTETE + tailleTexte];

  // Le groupe occupe les deux premiers octets. Le texte suit directement.
  wino.encodeUi16(GROUPE, paquet);
  memcpy(paquet + TAILLE_ENTETE, texte, tailleTexte);
  wino.send(DIFFUSION_MAC, paquet, sizeof(paquet));
  afficherMessage(LIGNE_ENVOI, paquet + TAILLE_ENTETE, tailleTexte);
}

void recevoirMessage() {
  uint8_t paquet[MAX_FRAME_LENGTH];
  uint8_t taille = sizeof(paquet);
  uint16_t sourceMac;

  if (!wino.recv(&sourceMac, paquet, &taille) || taille < TAILLE_ENTETE) {
    return;
  }
  if (wino.decodeUi16(paquet) != GROUPE) {
    return;
  }

  // La longueur reçue indique où finit le texte.
  Serial.print("Recu : ");
  Serial.write(paquet + TAILLE_ENTETE, taille - TAILLE_ENTETE);
  Serial.println();
  afficherMessage(LIGNE_RECEPTION, paquet + TAILLE_ENTETE, taille - TAILLE_ENTETE);

  if (ADRESSE_NOEUD == ADRESSE_RELAIS && !wino.isBusy()) {
    // Transmettre les mêmes octets. SimpleWiNo crée la nouvelle trame MAC.
    wino.send(DIFFUSION_MAC, paquet, taille);
    Serial.println("Relais demande");
    afficherMessage(LIGNE_ENVOI, paquet + TAILLE_ENTETE, taille - TAILLE_ENTETE);
  }
}

void setup() {
  BSP_BOARD_INIT();
  Serial.begin(115200);
  M5.begin(true, false, false);  // Initialiser l'ecran sans carte SD.
  M5.Power.begin();
  preparerEcran();
  wino.init();
  wino.set(NODE_SHORT_ADDRESS, ADRESSE_NOEUD);
  wino.set(NODE_PANID, PAN);
  // Réglages communs aux deux cartes et au diagnostic RF95.
  wino.set(NODE_FREQUENCY, 867700000);
  wino.set(NODE_BANDWIDTH, 125000);
  wino.set(NODE_SPREADING_FACTOR, 7);
  Serial.println("Taper e pour envoyer Bonjour.");
}

void loop() {
  wino.process();
  recevoirMessage();
  if (!wino.isBusy() && Serial.available() && Serial.read() == 'e') {
    envoyerBonjour();
  }
}
