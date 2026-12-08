# Étape 3 — Limiter la propagation avec le TTL

**Branche `etape-3`, §4.3 du TP.** Le TTL borne le nombre de sauts d’un paquet et empêche son relais indéfini.

## Points importants

- L’en-tête contient l’adresse multicast sur **2 octets**, puis le TTL sur **1 octet**. Le texte commence à l’octet d’indice 3.
- Selon la règle détaillée du §4.3, la source initialise le TTL à `0` et le relais l’augmente de 1. Une carte ignore un paquet reçu avec un TTL supérieur à `7`. La vidéo montre la convention décroissante avec un départ à `8`.
- L’écran affiche le TTL des messages envoyés et reçus. Le moniteur série signale le rejet, par exemple `Ignore (TTL=8)`.

## Vérification

Envoyer depuis A avec un TTL initial de `0`. B doit rediffuser avec `1`. Refaire un essai en initialisant temporairement A à `7`. B envoie la copie avec `8` et A l’écarte. Les 256 valeurs possibles du TTL ont été vérifiées en simulation.

[Voir le code](https://github.com/mydraa/SAE32-part2/blob/etape-3/etape_3/etape_3.ino) · [Installation et tests](https://github.com/mydraa/SAE32-part2/blob/etape-3/etape_3/README.md) · [Sommaire](../README.md)
