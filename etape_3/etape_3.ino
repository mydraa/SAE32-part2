#include <Arduino.h>
#include <M5Stack.h>
#include <SimpleWiNo.h>
#include <string.h>

const uint16_t ADRESSE_NOEUD = 0x0001;  // Changer pour chaque carte.
const uint16_t DIFFUSION_MAC = 0xFFFF;
const uint16_t PAN = 0x0032;
const uint16_t MULTICAST = 0x1234;
const uint8_t POSITION_TTL = 2;
const uint8_t TAILLE_ENTETE = 3;
const uint8_t TTL_MAX = 8;
const uint8_t TTL_INITIAL = TTL_MAX;
const int LIGNE_ENVOI = 111;
const int LIGNE_RECEPTION = 171;

SimpleWiNo wino;

void preparerEcran() {
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setTextColor(CYAN, BLACK);
  M5.Lcd.setCursor(12, 12);
  M5.Lcd.print("ETAPE 3 - TTL");

  M5.Lcd.setTextColor(WHITE, BLACK);
  M5.Lcd.setCursor(12, 42);
  M5.Lcd.printf("Noeud %04X  Groupe %04X", (unsigned)ADRESSE_NOEUD, (unsigned)MULTICAST);
  M5.Lcd.setCursor(12, 66);
  M5.Lcd.print("Taper e pour envoyer");
  M5.Lcd.setCursor(12, 91);
  M5.Lcd.print("Dernier envoi ou relais");
  M5.Lcd.setCursor(12, LIGNE_ENVOI);
  M5.Lcd.print("-");
  M5.Lcd.setCursor(12, 151);
  M5.Lcd.print("Dernier message recu");
  M5.Lcd.setCursor(12, LIGNE_RECEPTION);
  M5.Lcd.print("-");
}

void afficherMessage(int ligne, uint8_t ttl, const uint8_t* message, uint8_t taille) {
  // Le RF95 et l'ecran partagent le bus SPI.
  wino.sleep();
  M5.Lcd.fillRect(0, ligne, M5.Lcd.width(), 48, BLACK);
  M5.Lcd.setCursor(12, ligne);
  M5.Lcd.printf("TTL=%u  ", (unsigned)ttl);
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

  // Le TTL occupe l'octet situé entre l'adresse de groupe et le texte.
  wino.encodeUi16(MULTICAST, paquet);
  paquet[POSITION_TTL] = TTL_INITIAL;
  memcpy(paquet + TAILLE_ENTETE, texte, tailleTexte);
  wino.send(DIFFUSION_MAC, paquet, sizeof(paquet));
  afficherMessage(LIGNE_ENVOI, TTL_INITIAL, paquet + TAILLE_ENTETE, tailleTexte);
}

void recevoirMessage() {
  uint8_t paquet[MAX_FRAME_LENGTH];
  uint8_t taille = sizeof(paquet);
  uint16_t sourceMac;

  if (!wino.recv(&sourceMac, paquet, &taille) || taille < TAILLE_ENTETE) {
    return;
  }
  if (wino.decodeUi16(paquet) != MULTICAST) {
    return;
  }

  uint8_t ttl = paquet[POSITION_TTL];
  if (ttl == 0 || ttl > TTL_MAX) {
    Serial.printf("Ignore (TTL=%u)\n", (unsigned)ttl);
    return;
  }

  // La longueur reçue indique où finit le texte.
  Serial.printf("Recu (TTL=%u) : ", (unsigned)ttl);
  Serial.write(paquet + TAILLE_ENTETE, taille - TAILLE_ENTETE);
  Serial.println();
  afficherMessage(LIGNE_RECEPTION, ttl, paquet + TAILLE_ENTETE, taille - TAILLE_ENTETE);

  // Chaque saut consomme une unité de TTL.
  paquet[POSITION_TTL] = ttl - 1;
  if (paquet[POSITION_TTL] == 0) {
    Serial.println("TTL expire au relais");
    return;
  }
  if (wino.isBusy()) {
    return;
  }

  wino.send(DIFFUSION_MAC, paquet, taille);
  Serial.printf("Relais demande (TTL=%u)\n", (unsigned)paquet[POSITION_TTL]);
  afficherMessage(LIGNE_ENVOI, paquet[POSITION_TTL], paquet + TAILLE_ENTETE,
                  taille - TAILLE_ENTETE);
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
  // Réglages communs à tous les nœuds et au diagnostic RF95.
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
