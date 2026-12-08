# Étape 3 — Limiter la propagation avec le TTL

Le croquis applique la règle détaillée du §4.3 du TP. La source initialise le TTL à `0`, le relais l’augmente de 1 et une carte ignore le paquet si elle reçoit un TTL supérieur à `TTL_MAX = 7`. Le début du §4.3 parle aussi de décrémenter le TTL. La vidéo 3 montre cette convention avec un départ à `8` et un arrêt à `0`. La branche utilise le compteur croissant et le seuil 7 de la fin du §4.3.

## Format du paquet réseau

| Octets | Contenu |
| --- | --- |
| 0 et 1 | Adresse multicast sur 16 bits |
| 2 | TTL sur 8 bits |
| À partir de 3 | Texte du message |

La source écrit le groupe, le TTL et le texte, puis diffuse le paquet à l’adresse MAC `0xFFFF`. À la réception, une carte vérifie la longueur de l’en-tête, le groupe et le TTL avant d’afficher le message. Si B reçoit un paquet valide et que SimpleWiNo est libre, elle rediffuse le paquet avec le TTL augmenté. Le groupe et le texte sont conservés.

## Compiler et téléverser

1. Récupérer la branche `etape-3`. Avec **PlatformIO**, ouvrir la racine du dépôt et choisir **Build**. Le [fichier de configuration](../platformio.ini) charge les bibliothèques du TP et `M5Stack` 0.4.6. Avec **Arduino IDE**, installer les bibliothèques selon le [README de l’étape 1](../etape_1/README.md), choisir **M5Stack Core ESP32** et ouvrir [etape_3.ino](etape_3.ino).
2. Téléverser le même croquis sur les deux cartes. Régler `ADRESSE_NOEUD` sur `0x0001` pour A et `0x0002` pour B. B est le relais. Conserver les mêmes `PAN`, `GROUPE` et réglages RF95 sur les deux cartes.
3. Ouvrir les moniteurs série à **115200 bauds**. Les zones d’envoi et de réception de chaque écran indiquent le TTL du message correspondant.

## Tester le TTL avec deux cartes

1. Avec `TTL_INITIAL = 0`, taper `e` dans le moniteur de A. B affiche `TTL=0  Bonjour` dans la zone de réception, puis `TTL=1  Bonjour` dans la zone d’envoi. A reçoit la copie avec `TTL=1`.
2. Sur A, régler temporairement `TTL_INITIAL = 7` et téléverser. Envoyer un nouveau message. B reçoit le TTL `7` et rediffuse avec `8`. A écrit `Ignore (TTL=8)` dans son moniteur et ne change pas sa zone de réception.
3. Remettre `TTL_INITIAL = 0` sur A et téléverser de nouveau après le test.

```mermaid
sequenceDiagram
    participant A as A · source
    participant B as B · relais
    A->>B: Bonjour, TTL 7
    Note over B: TTL accepté
    B->>A: Bonjour, TTL 8
    Note over A: Paquet ignoré
```

Le croquis compile pour le M5Stack Core ESP32. Le test simulé sur PC couvre les 256 valeurs du TTL. Il vérifie l’en-tête, le filtrage par groupe, l’incrément du compteur par B et le rejet des valeurs supérieures à 7. Le test sur les cartes reste à faire.
