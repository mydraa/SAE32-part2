# Étape 6 — Mémoriser les dix derniers paquets relayés

Selon le §4.6 du TP, B cherche le couple **adresse source et numéro de séquence** dans les dix dernières entrées de son historique. Si les deux champs correspondent à une entrée, B affiche la réception et écarte la copie à la réémission.

Le format du paquet reste celui de l’étape 5. L’étape 6 suit la convention de la vidéo pour le TTL. La source part à `8` et le relais retire `1` avant chaque réémission. À `1`, la carte peut afficher le message reçu et le relais s’arrête. Une valeur reçue à `0` ou supérieure à `8` est ignorée. Utiliser le croquis de l’étape 6 sur toutes les cartes du test pour appliquer la même convention de TTL.

Après confirmation de l’émission par SimpleWiNo, le relais stocke le couple à la prochaine case du tableau. Après la dixième case, l’index revient à zéro et chaque ajout remplace le couple le plus ancien. Un doublon, un TTL expiré ou un échec d’émission laisse la table intacte.

```mermaid
sequenceDiagram
    participant A as A · source
    participant B as B · relais
    A->>B: Source A, séquence 0, TTL 8
    B->>A: Source A, séquence 0, TTL 7
    A->>B: Source A, séquence 1, TTL 8
    B->>A: Source A, séquence 1, TTL 7
    A->>B: Rejeu du paquet A/0, TTL 8
    Note over B: Le couple A/0 figure encore dans le tableau
```

## Compiler et téléverser

1. Récupérer la branche `etape-6`. Avec PlatformIO, ouvrir la racine du dépôt et choisir **Build**, puis **Upload**. La [configuration](../platformio.ini) charge les bibliothèques du TP et `M5Stack` 0.4.6. Dans Arduino IDE, installer les bibliothèques comme pour [l’étape 1](../etape_1/README.md), sélectionner **M5Stack Core ESP32** et ouvrir [etape_6.ino](etape_6.ino).
2. Régler `ADRESSE_NOEUD` sur `0x0001` pour A et `0x0002` pour B, puis téléverser sur chacune. B est le relais. Conserver les mêmes `PAN`, `GROUPE` et réglages RF95. Ouvrir les moniteurs série à **115200 bauds**.

## Tester avec deux cartes

1. Redémarrer A et B pour repartir avec la séquence à 0 et un historique vide. Sur A, taper `e` deux fois pour envoyer `#0` et `#1`. Pour chaque envoi, vérifier le TTL reçu à `8` sur B et le TTL relayé à `7`. Attendre `Relais confirme` sur B entre les deux envois.
2. Taper `p` sur A pour rejouer le paquet `#0`. B doit écrire `Doublon ignore par le relais`, même si son dernier relais était celui de `#1`.
3. Envoyer les huit nouveaux paquets `#2` à `#9` avec `e`, en attendant chaque confirmation. L’historique indique `10/10`. Rejouer `#0` avec `p` pour vérifier que B l’écarte encore.
4. Envoyer `#10` avec `e`. Son relais remplace `#0`, le plus ancien. Taper de nouveau `p` et vérifier que B confirme cette fois le relais. La commande `r` reste disponible pour rejouer le dernier envoi de A.
5. Pour vérifier l’arrêt du relais, régler temporairement `TTL_INITIAL = 1` sur A et téléverser. Après un envoi, B affiche le message reçu et écrit `TTL expire au relais`. Rétablir `TTL_INITIAL = TTL_MAX` sur A après le test.

Le croquis compile pour le M5Stack Core ESP32. Le test simulé du TTL a couvert les 256 valeurs possibles et vérifié que l’arrêt à `1` ne change pas l’historique. Le remplacement du couple le plus ancien a aussi été vérifié avec le TTL décroissant. L’essai radio reste à valider sur deux cartes.
