# Étape 1 — Envoyer un message à un groupe

Cette étape correspond au §4.1 du TP *SAE 3.2 — couche réseau*. La première vidéo montre comment un message pourra atteindre un nœud éloigné. Ici, on réalise le premier saut. Une carte diffuse `Bonjour` à ses voisins radio et chaque voisin lit l’adresse de groupe pour décider s’il affiche le texte. Le relais commence à l’étape 2.

## Vérifier chaque M5Stack en USB

1. Brancher une carte avec un câble USB de données. Dans l’IDE Arduino, installer le paquet de cartes M5Stack et sélectionner le modèle inscrit sur le boîtier. [Installation du paquet de cartes](https://docs.m5stack.com/en/arduino/arduino_board)
2. Ouvrir [test_usb.ino](tests/test_usb/test_usb.ino) comme croquis indépendant. Sélectionner le port qui apparaît au branchement, puis cliquer sur **Vérifier** et **Téléverser**.
3. Ouvrir le moniteur série à **115200 bauds**, saisir la lettre minuscule `t` et appuyer sur Entrée. La carte doit répondre `M5Stack USB OK` à chaque essai. Répéter sur l’autre carte.

Ce test utilise uniquement le support Arduino de la carte. Il vérifie le téléversement et les deux sens de la liaison USB. Le test suivant utilise les modules radio.

## Installer l’étape 1 sur A et B

Télécharger le dépôt complet. Les archives [SimpleWiNo.zip](../SimpleWiNo.zip) et [radiohead-lab.zip](../radiohead-lab.zip) sont les versions du TP. La première contient le support M5Stack et les fichiers `utility/utils.h` et `utility/utils.cpp`. La seconde contient le pilote RF95 adapté. Le montage utilise **GPIO 5 pour CS** et **GPIO 36 pour DIO0**.

1. **Avec PlatformIO**, ouvrir la racine du dépôt, où se trouve [platformio.ini](../platformio.ini). Choisir **Build**. PlatformIO charge les deux ZIP et compile pour `m5stack-core-esp32`. **Avec l’IDE Arduino**, sélectionner le M5Stack Core ESP32, installer chaque ZIP par **Croquis → Inclure une bibliothèque → Ajouter la bibliothèque .ZIP**, puis ouvrir [etape_1.ino](etape_1.ino). Si plusieurs versions de RadioHead sont installées, vérifier que l’IDE sélectionne celle du labo.
2. Brancher A, garder `ADRESSE_NOEUD = 0x0001` et téléverser sur son port USB. Brancher B, remplacer cette valeur par `0x0002` et téléverser sur le port de B. Garder le même `PAN = 0x0032` et le même `GROUPE = 0x1234` sur les deux cartes. Ce sont les valeurs d’exemple de la démonstration.
3. Placer les deux cartes à portée directe. Le croquis règle les deux radios à **867,7 MHz**, avec une bande passante de **125 kHz** et un facteur d’étalement **SF7**. Cette fréquence reprend celle de `LoRaSpyM5.ino`. L’exemple `NewBaseLoRa` de l’archive propose 868,1 MHz.

## Format et traitement

| Position dans le paquet réseau | Contenu |
| --- | --- |
| Octets 0 et 1 | Adresse multicast sur 16 bits, écrite et lue avec SimpleWiNo |
| À partir de l’octet 2 | Texte du message (7 octets pour `Bonjour`) |

**Émission.** À la saisie de `e`, écrire l’adresse du groupe, ajouter le texte, puis confier les 9 octets à SimpleWiNo avec l’adresse de diffusion MAC `0xFFFF`.

**Réception.** Si le paquet contient au moins deux octets, lire l’adresse de groupe. Si elle correspond au groupe local, afficher les octets qui suivent. Sinon, ignorer le paquet.

```mermaid
sequenceDiagram
    participant A as A (groupe 0x1234)
    participant B as B (groupe 0x1234)
    participant C as C (autre groupe, facultatif)
    Note over A: Saisie de e
    A->>B: Même diffusion MAC 0xFFFF
    A->>C: Même diffusion MAC 0xFFFF
    Note over B: Affiche « Recu : Bonjour »
    Note over C: Ignore le paquet
```

## Démonstration avec deux cartes

1. Ouvrir un moniteur série par carte à **115200 bauds**. Sur A, saisir `e` puis valider. Sur B, vérifier que la ligne `Recu : Bonjour` apparaît une fois.
2. Saisir `e` sur B. La même ligne doit apparaître sur A. Chaque carte peut donc émettre et recevoir avec le même programme.
3. Sur B, changer uniquement `GROUPE` en `0x1235`, téléverser et rouvrir le moniteur. Envoyer depuis A. B doit rester silencieuse. Remettre B dans le groupe `0x1234` et recommencer pour vérifier que l’affichage revient.

## Observer la trame radio

Le [diagnostic RF95](tests/test_rf95/test_rf95.ino) sert de récepteur d’écoute. Il utilise le mot de synchronisation `0x34` de SimpleWiNo et lit les trames avec l’en-tête du labo.

1. Garder le programme de l’étape 1 sur A. Pour l’écoute, utiliser une troisième carte ou remplacer temporairement le programme de B.
2. Avec PlatformIO, ouvrir le dossier `etape_1/tests` et choisir **Upload**. Sa [configuration](tests/platformio.ini) charge le pilote du TP et la bibliothèque M5Stack. Avec Arduino, installer aussi `M5Stack` (version compilée 0.4.6), ouvrir le croquis de diagnostic et le téléverser.
3. Ouvrir le moniteur du récepteur à **115200 bauds**, puis appuyer sur Reset. Attendre `RF95 OK. En ecoute.` et envoyer `e` depuis A. Chercher une ligne `RX` contenant `42 6F 6E 6A 6F 75 72`, les octets de `Bonjour`. Si B a servi à l’écoute, lui téléverser de nouveau le croquis de l’étape 1 avec son adresse avant de tester le filtrage.

**Vérifications.** Le programme de l’étape 1, le test USB et le diagnostic RF95 compilent pour le M5Stack Core ESP32. Les deux programmes radio ont été compilés avec le pilote du TP. Le filtrage a aussi été testé sur PC avec une radio simulée. L’échange radio réel reste à valider avec les deux cartes.
