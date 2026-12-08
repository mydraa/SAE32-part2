# Étape 2 — Relayer un paquet multicast

**Branche `etape-2`, §4.2 du TP.** Un relais étend la portée en rediffusant un message qu’il vient de recevoir.

## Points importants

- Pour la démonstration, la carte B d’adresse `0x0002` est le seul relais. Toutes les cartes utilisent le même croquis, avec des adresses distinctes.
- Après avoir vérifié le groupe, B demande une nouvelle diffusion vers `0xFFFF` si SimpleWiNo est libre. Les octets de l’adresse multicast et du texte restent identiques. SimpleWiNo crée une nouvelle trame MAC pour le relais.
- Les zones de réception et d’envoi de B montrent le message reçu et la demande de relais. Une destination hors de portée de A peut alors recevoir la copie de B.

## Vérification

Avec deux cartes, envoyer `e` depuis A et vérifier que B affiche le message dans les deux zones. Avec une troisième carte C hors de portée de A, comparer sa réception avec B éteinte puis allumée. La retransmission des mêmes octets a été vérifiée en simulation.

[Voir le code](https://github.com/mydraa/SAE32-part2/blob/etape-2/etape_2/etape_2.ino) · [Installation et tests](https://github.com/mydraa/SAE32-part2/blob/etape-2/etape_2/README.md) · [Sommaire](../README.md)
