# Étape 6 — Mémoriser les dix derniers paquets relayés

Selon le §4.6 du TP, B cherche le couple **adresse source et numéro de séquence** dans les dix dernières entrées de son historique. Si les deux champs correspondent à une entrée, B affiche la réception et écarte la copie à la réémission.

Le format du paquet et le TTL restent ceux de l’étape 5. Après confirmation de l’émission par SimpleWiNo, le relais stocke le couple à la prochaine case du tableau. Après la dixième case, l’index revient à zéro et chaque ajout remplace le couple le plus ancien. Un doublon ne fait pas avancer cet index. Un échec d’émission laisse la table intacte.

```mermaid
sequenceDiagram
    participant A as A · source
    participant B as B · relais
    A->>B: Source A, séquence 0, TTL 0
    B->>A: Source A, séquence 0, TTL 1
    A->>B: Source A, séquence 1, TTL 0
    B->>A: Source A, séquence 1, TTL 1
    A->>B: Rejeu du paquet A/0
    Note over B: Le couple A/0 figure encore dans le tableau
```

## Compiler et téléverser

1. Récupérer la branche `etape-6`. Avec PlatformIO, ouvrir la racine du dépôt et choisir **Build**, puis **Upload**. La [configuration](../platformio.ini) charge les bibliothèques du TP et `M5Stack` 0.4.6. Dans Arduino IDE, installer les bibliothèques comme pour [l’étape 1](../etape_1/README.md), sélectionner **M5Stack Core ESP32** et ouvrir [etape_6.ino](etape_6.ino).
2. Régler `ADRESSE_NOEUD` sur `0x0001` pour A et `0x0002` pour B, puis téléverser sur chacune. B est le relais. Conserver les mêmes `PAN`, `GROUPE` et réglages RF95. Ouvrir les moniteurs série à **115200 bauds**.

## Tester avec deux cartes

1. Redémarrer A et B pour repartir avec la séquence à 0 et un historique vide. Sur A, taper `e` deux fois pour envoyer `#0` et `#1`. Après chaque envoi, attendre `Relais confirme` sur B.
2. Taper `p` sur A pour rejouer le paquet `#0`. B doit écrire `Doublon ignore par le relais`, même si son dernier relais était celui de `#1`.
3. Envoyer les huit nouveaux paquets `#2` à `#9` avec `e`, en attendant chaque confirmation. L’historique indique `10/10`. Rejouer `#0` avec `p` pour vérifier que B l’écarte encore.
4. Envoyer `#10` avec `e`. Son relais remplace `#0`, le plus ancien. Taper de nouveau `p` et vérifier que B confirme cette fois le relais. La commande `r` reste disponible pour rejouer le dernier envoi de A.

Le croquis compile pour le M5Stack Core ESP32. Le test simulé a vérifié la limite de dix couples, le remplacement du plus ancien sur plusieurs tours du tableau et la conservation de l’historique en cas d’échec d’émission. L’essai radio reste à valider sur deux cartes.
