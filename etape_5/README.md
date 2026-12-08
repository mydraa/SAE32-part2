# Étape 5 — Filtrer les doublons au relais

Selon le §4.5 du TP, B compare l’adresse de la source initiale et le numéro de séquence au dernier couple relayé. Si les deux champs correspondent, B affiche la réception et écarte la copie au moment du relais. Un paquet d’une autre source ou portant un autre numéro peut être relayé. B remplace le couple mémorisé lorsque SimpleWiNo confirme l’émission MAC.

Le format est celui de l’étape 4. Le paquet contient l’adresse multicast sur deux octets, le TTL sur un octet, l’adresse source sur deux octets, le numéro sur un octet, puis le texte. Le relais incrémente le TTL. Comme il conserve un seul couple, une ancienne copie peut être relayée après un paquet différent.

```mermaid
sequenceDiagram
    participant A as A · source
    participant B as B · relais
    A->>B: Source A, séquence 0, TTL 0
    B->>A: Source A, séquence 0, TTL 1
    A->>B: Même paquet réseau A/0, nouvelle trame MAC
    Note over B: Copie écartée au relais
    A->>B: Source A, séquence 1, TTL 0
    B->>A: Source A, séquence 1, TTL 1
```

## Compiler et téléverser

1. Récupérer la branche `etape-5`. Ouvrir la racine dans PlatformIO, puis choisir **Build** et **Upload**. La [configuration](../platformio.ini) charge les bibliothèques du TP et `M5Stack` 0.4.6. Dans Arduino IDE, suivre l’installation des bibliothèques de [l’étape 1](../etape_1/README.md), sélectionner **M5Stack Core ESP32** et ouvrir [etape_5.ino](etape_5.ino).
2. Régler `ADRESSE_NOEUD` sur `0x0001` pour A et `0x0002` pour B, puis téléverser chaque carte. B est le relais. Conserver les mêmes `PAN`, `GROUPE` et réglages RF95. Ouvrir les moniteurs série à **115200 bauds**.

## Tester avec deux cartes

1. Depuis A, saisir `e` pour envoyer `Bonjour` avec le couple `S0001 #0`. Sur B, attendre `Relais confirme`. A doit recevoir la copie avec un TTL de 1.
2. Depuis A, saisir `r` pour rejouer le même paquet réseau. SimpleWiNo lui donne une nouvelle séquence MAC. B affiche la réception et écrit `Doublon ignore par le relais`. Sa zone d’envoi garde la valeur précédente. A ne reçoit pas de copie relayée.
3. Depuis A, saisir de nouveau `e`. Le numéro passe à `#1` et B confirme un nouveau relais.

Le croquis compile pour le M5Stack Core ESP32. Le test simulé vérifie qu’un changement de source ou de numéro permet un nouveau relais, qu’un ancien couple peut repasser après un couple différent et qu’un échec d’émission conserve le dernier couple confirmé. Le test radio reste à valider sur deux cartes.
