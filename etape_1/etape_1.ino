#include <Arduino.h>
#include <SimpleWiNo.h>
#include <string.h>

const uint16_t ADRESSE_NOEUD = 0x0001;  // Changer pour chaque carte.
const uint16_t PAN = 0x0032;
const uint16_t GROUPE = 0x1234;
const uint8_t TAILLE_ENTETE = 2;

SimpleWiNo wino;

void envoyerBonjour() {
  const char texte[] = "Bonjour";
  const uint8_t tailleTexte = sizeof(texte) - 1;
  uint8_t paquet[TAILLE_ENTETE + tailleTexte];

  // Le groupe occupe les deux premiers octets. Le texte suit directement.
  wino.encodeUi16(GROUPE, paquet);
  memcpy(paquet + TAILLE_ENTETE, texte, tailleTexte);
  wino.send(0xFFFF, paquet, sizeof(paquet));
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
}

void setup() {
  BSP_BOARD_INIT();
  Serial.begin(115200);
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
  if (Serial.available() && Serial.read() == 'e') {
    envoyerBonjour();
  }
}
