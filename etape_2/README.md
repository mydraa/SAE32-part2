# Étape 2 — Relayer un paquet multicast

Le §4.2 du TP demande au routeur de réémettre le paquet quand l’adresse multicast correspond à son groupe. Le format reste celui du §4.1. Les deux premiers octets contiennent l’adresse multicast, suivie du texte. Le relais envoie les mêmes octets à l’adresse de diffusion MAC `0xFFFF`.

## Préparer les cartes

1. Récupérer la branche `etape-2` du dépôt. Avec **PlatformIO**, ouvrir la racine du dépôt et choisir **Build**. Le [fichier de configuration](../platformio.ini) charge les bibliothèques du TP et `M5Stack` 0.4.6. Avec **Arduino IDE**, installer les mêmes bibliothèques que pour [l’étape 1](../etape_1/README.md#installer-létape-1-sur-a-et-b), sélectionner **M5Stack Core ESP32** et ouvrir [etape_2.ino](etape_2.ino).
2. Téléverser le même croquis sur chaque carte en réglant `ADRESSE_NOEUD` sur `0x0001` pour A, `0x0002` pour B et `0x0003` pour C si elle est disponible. Laisser `ADRESSE_RELAIS = 0x0002` sur toutes les cartes. L’écran de B indique **Relais actif**.
3. Garder `PAN = 0x0032`, `GROUPE = 0x1234` et les mêmes réglages RF95 sur toutes les cartes. Ouvrir les moniteurs série à **115200 bauds**.

La démonstration active un seul relais. Avec plusieurs relais qui répètent chaque copie, les retransmissions peuvent continuer en boucle. Le TP introduit la limite de durée de vie au §4.3.

## Traitement d’un paquet

- À la saisie de `e`, la carte diffuse `Bonjour` avec l’adresse de groupe dans l’en-tête réseau.
- En réception, toute carte vérifie le groupe et affiche les paquets destinés à son groupe. B transmet aussi le paquet complet si SimpleWiNo est disponible pour l’envoi.

```mermaid
sequenceDiagram
    participant A as A · source
    participant B as B · relais
    participant C as C · destination
    A->>B: Diffusion du paquet multicast
    B->>C: Nouvelle diffusion du même paquet réseau
    Note over C: Affiche Bonjour
```

## Faire la démonstration

1. **Avec deux cartes**, envoyer `e` depuis A. B affiche `Bonjour` dans les zones de réception et d’envoi, puis écrit `Relais demande` dans le moniteur série. A peut recevoir la copie de B et l’afficher.
2. **Avec trois cartes**, placer C hors de portée directe de A, avec B à portée des deux. Éteindre B et envoyer depuis A pour vérifier que C ne reçoit rien. Rallumer B et refaire l’envoi. C doit maintenant afficher `Bonjour`.
3. Téléverser B avec `GROUPE = 0x1235` et refaire l’envoi depuis A. Vérifier que B n’affiche aucun nouveau message et n’écrit pas `Relais demande`. Remettre B dans le groupe `0x1234` pour retrouver le relais.

L’écran affiche une demande d’envoi. La réception sur A ou C permet de vérifier que la copie a circulé sur la radio.

**Vérifications.** Le croquis compile pour le M5Stack Core ESP32. Sur PC, un test avec une radio et un écran simulés a vérifié l’envoi, le filtrage par groupe et la réémission du paquet à l’identique par B. L’échange radio reste à valider sur les cartes.
