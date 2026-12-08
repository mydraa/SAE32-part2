# Étape 4 — Identifier la source et le paquet

Le §4.4 du TP ajoute deux champs à l’en-tête réseau. La carte qui crée le paquet écrit sa propre adresse et attribue un numéro à chaque nouvel envoi. Chaque carte possède son compteur de 0 à 255, qui revient à 0 après 255 ou au redémarrage. Le couple adresse source et numéro permet de distinguer deux envois successifs, même quand les deux contiennent `Bonjour`.

## Format du paquet réseau

| Octets | Contenu |
| --- | --- |
| 0 et 1 | Adresse multicast sur 16 bits |
| 2 | TTL sur 8 bits |
| 3 et 4 | Adresse de la source initiale sur 16 bits |
| 5 | Numéro de séquence sur 8 bits |
| À partir de 6 | Texte du message |

Une carte vérifie la longueur de l’en-tête, le groupe et le TTL avant d’afficher le message. À la réémission, le relais modifie uniquement le TTL dans le paquet réseau. SimpleWiNo crée une nouvelle trame avec l’adresse MAC du relais. Le filtrage des doublons avec le couple source et numéro arrive au §4.5.

```mermaid
sequenceDiagram
    participant A as A · source
    participant B as B · relais
    A->>B: MAC 0001, source 0001, séquence 0, TTL 0
    B->>A: MAC 0002, source 0001, séquence 0, TTL 1
    A->>B: MAC 0001, source 0001, séquence 1, TTL 0
    B->>A: MAC 0002, source 0001, séquence 1, TTL 1
```

## Compiler et téléverser

1. Récupérer la branche `etape-4`. Avec **PlatformIO**, ouvrir la racine du dépôt et choisir **Build**. Le [fichier de configuration](../platformio.ini) charge les bibliothèques du TP et `M5Stack` 0.4.6. Avec **Arduino IDE**, installer les bibliothèques selon le [README de l’étape 1](../etape_1/README.md), sélectionner **M5Stack Core ESP32** et ouvrir [etape_4.ino](etape_4.ino).
2. Téléverser le croquis avec `ADRESSE_NOEUD = 0x0001` pour A et `0x0002` pour B. B est le relais. Conserver les mêmes `PAN`, `GROUPE` et réglages RF95 sur les deux cartes, avec `TTL_INITIAL = 0`.
3. Ouvrir les moniteurs série à **115200 bauds**. Les zones de l’écran indiquent le TTL, la source hexadécimale après `S` et le numéro décimal après `#`.

## Tester avec deux cartes

1. Après démarrage, taper `e` sur A. B affiche `TTL=0 S0001 #0 Bonjour` dans la zone de réception et `TTL=1 S0001 #0 Bonjour` dans la zone d’envoi. Sur A, le moniteur série indique `MAC=0002, SRC=0001, SEQ=0` pour la copie relayée.
2. Une fois la copie reçue, taper de nouveau `e` sur A. Le texte reste identique et le numéro passe à `#1` sur les deux cartes.
3. Taper `e` sur B. A doit recevoir un nouvel envoi avec `S0002 #0`. B utilise son propre compteur quand elle crée un paquet.

Le croquis compile pour le M5Stack Core ESP32. Le test simulé sur PC a vérifié le format du paquet, la conservation de la source et du numéro au relais, ainsi que le retour du compteur à 0 après 255. L’échange radio reste à valider sur deux cartes.
