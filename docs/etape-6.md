# Étape 6 — Garder en mémoire dix paquets relayés

**Branche `etape-6`, §4.6 du TP.** Le relais peut écarter une copie même si plusieurs paquets ont été relayés depuis son premier passage.

## Points importants

- B cherche le couple source et numéro dans un tableau de **10 entrées**. Un couple trouvé suffit pour écarter la copie au relais.
- Un relais confirmé remplit la prochaine case du tableau. Après la dixième case, l’index repart à zéro. Chaque confirmation remplace alors le couple le plus ancien.
- Une copie écartée ou un échec d’émission ne change pas l’historique. B affiche son remplissage dans le moniteur série, jusqu’à `10/10`.
- Le TTL commence à `8` et diminue de `1` à chaque relais. Un paquet reçu avec un TTL de `1` peut s’afficher, mais il s’arrête au relais.
- La commande `p` rejoue le paquet numéro `#0` pour vérifier que le relais le reconnaît après d’autres envois. La commande `r` rejoue le dernier envoi.

## Vérification

Depuis A, envoyer les paquets `#0` à `#9` avec `e` et attendre la confirmation de B après chaque envoi. Taper `p`. B doit écarter `#0`. Après avoir envoyé et relayé `#10`, taper à nouveau `p`. B doit maintenant relayer `#0`, sorti du tableau. Ce scénario et plusieurs tours du tableau ont été vérifiés en simulation.

Sur B, vérifier aussi que le TTL passe de `8` à `7`. En configurant temporairement A avec un TTL initial de `1`, B doit écrire `TTL expire au relais`. Charger le croquis de l’étape 6 sur les deux cartes.

[Voir le code](https://github.com/mydraa/SAE32-part2/blob/etape-6/etape_6/etape_6.ino) · [Installation et tests](https://github.com/mydraa/SAE32-part2/blob/etape-6/etape_6/README.md) · [Sommaire](../README.md)
