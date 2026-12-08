#include <Arduino.h>
#include <M5Stack.h>
#include <SimpleWiNo.h>
#include <string.h>

const uint16_t ADRESSE_NOEUD = 0x0001;  // Changer pour chaque carte.
const uint16_t ADRESSE_RELAIS = 0x0002; // Carte B dans la démonstration.
const uint16_t DIFFUSION_MAC = 0xFFFF;
const uint16_t PAN = 0x0032;
const uint16_t GROUPE = 0x1234;
const uint8_t POSITION_TTL = 2;
const uint8_t POSITION_SOURCE = 3;
const uint8_t POSITION_SEQUENCE = 5;
const uint8_t TAILLE_ENTETE = 6;
const uint8_t TTL_MAX = 8;
const uint8_t TTL_INITIAL = TTL_MAX;
const uint8_t TAILLE_HISTORIQUE = 10;
const int LIGNE_ENVOI = 111;
const int LIGNE_RECEPTION = 171;

struct IdentifiantPaquet {
  uint16_t source;
  uint8_t numero;
};

SimpleWiNo wino;
uint8_t prochainNumero = 0;
bool aDejaEmis = false;
IdentifiantPaquet historique[TAILLE_HISTORIQUE];
uint8_t nombreRelaisMemorises = 0;
uint8_t prochaineCase = 0;
IdentifiantPaquet relaisEnAttente;
bool relaisEnCours = false;

void preparerEcran() {
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setTextColor(CYAN, BLACK);
  M5.Lcd.setCursor(12, 12);
  M5.Lcd.print("ETAPE 6 - HISTORIQUE");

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

void afficherMessage(int ligne, uint8_t* paquet, uint8_t taille) {
  uint16_t source = wino.decodeUi16(paquet + POSITION_SOURCE);
  uint8_t numero = paquet[POSITION_SEQUENCE];

  // Le RF95 et l'ecran partagent le bus SPI.
  wino.sleep();
  M5.Lcd.fillRect(0, ligne, M5.Lcd.width(), 48, BLACK);
  M5.Lcd.setCursor(12, ligne);
  M5.Lcd.printf("TTL=%u S%04X #%u ", (unsigned)paquet[POSITION_TTL],
                (unsigned)source, (unsigned)numero);
  for (uint8_t i = TAILLE_ENTETE; i < taille; i++) {
    uint8_t octet = paquet[i];
    M5.Lcd.write(octet >= 32 && octet <= 126 ? octet : '.');
  }
  wino.wake();
}

void envoyerBonjour(uint8_t numero) {
  const char texte[] = "Bonjour";
  const uint8_t tailleTexte = sizeof(texte) - 1;
  uint8_t paquet[TAILLE_ENTETE + tailleTexte];

  // La source écrit l'identifiant du paquet dans l'en-tête réseau.
  wino.encodeUi16(GROUPE, paquet);
  paquet[POSITION_TTL] = TTL_INITIAL;
  wino.encodeUi16(ADRESSE_NOEUD, paquet + POSITION_SOURCE);
  paquet[POSITION_SEQUENCE] = numero;
  memcpy(paquet + TAILLE_ENTETE, texte, tailleTexte);
  wino.send(DIFFUSION_MAC, paquet, sizeof(paquet));
  afficherMessage(LIGNE_ENVOI, paquet, sizeof(paquet));
}

bool isPacketRouted(const IdentifiantPaquet& id) {
  for (uint8_t i = 0; i < nombreRelaisMemorises; i++) {
    if (historique[i].source == id.source && historique[i].numero == id.numero) {
      return true;
    }
  }
  return false;
}

void confirmerRelais() {
  if (!relaisEnCours || wino.isBusy()) {
    return;
  }
  relaisEnCours = false;

  // Après remplissage, chaque relais confirmé remplace le plus ancien.
  if (wino.getLastDataConfirmStatus() == MCPS_DATA_CONFIRM_STATUS_SUCCESS) {
    historique[prochaineCase] = relaisEnAttente;
    prochaineCase = (prochaineCase + 1) % TAILLE_HISTORIQUE;
    if (nombreRelaisMemorises < TAILLE_HISTORIQUE) {
      nombreRelaisMemorises++;
    }
    Serial.printf("Relais confirme (historique=%u/%u)\n", (unsigned)nombreRelaisMemorises,
                  (unsigned)TAILLE_HISTORIQUE);
  } else {
    Serial.println("Echec du relais");
  }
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

  uint8_t ttl = paquet[POSITION_TTL];
  if (ttl == 0 || ttl > TTL_MAX) {
    Serial.printf("Ignore (TTL=%u)\n", (unsigned)ttl);
    return;
  }

  uint16_t source = wino.decodeUi16(paquet + POSITION_SOURCE);
  Serial.printf("Recu (TTL=%u, MAC=%04X, SRC=%04X, SEQ=%u) : ", (unsigned)ttl,
                (unsigned)sourceMac, (unsigned)source, (unsigned)paquet[POSITION_SEQUENCE]);
  Serial.write(paquet + TAILLE_ENTETE, taille - TAILLE_ENTETE);
  Serial.println();
  afficherMessage(LIGNE_RECEPTION, paquet, taille);

  if (ADRESSE_NOEUD == ADRESSE_RELAIS && !wino.isBusy()) {
    if (ttl == 1) {
      Serial.println("TTL expire au relais");
      return;
    }

    const IdentifiantPaquet id = {source, paquet[POSITION_SEQUENCE]};
    if (isPacketRouted(id)) {
      Serial.println("Doublon ignore par le relais");
      return;
    }

    // Consommer un saut sans modifier l'identifiant du paquet.
    paquet[POSITION_TTL] = ttl - 1;
    wino.send(DIFFUSION_MAC, paquet, taille);
    relaisEnAttente = id;
    relaisEnCours = true;
    Serial.printf("Relais demande (TTL=%u)\n", (unsigned)paquet[POSITION_TTL]);
    afficherMessage(LIGNE_ENVOI, paquet, taille);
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
  Serial.println("Taper e pour envoyer, r pour rejouer le dernier envoi ou p pour rejouer #0.");
}

void loop() {
  wino.process();
  confirmerRelais();
  recevoirMessage();
  if (!wino.isBusy() && Serial.available()) {
    int commande = Serial.read();
    if (commande == 'e') {
      envoyerBonjour(prochainNumero++);
      aDejaEmis = true;
    } else if (commande == 'r' && aDejaEmis) {
      // Nouvelle trame MAC avec le même paquet réseau, pour le test.
      envoyerBonjour(static_cast<uint8_t>(prochainNumero - 1));
    } else if (commande == 'p' && aDejaEmis) {
      envoyerBonjour(0);
    }
  }
}
