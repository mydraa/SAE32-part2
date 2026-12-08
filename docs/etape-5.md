# Étape 5 — Écarter une copie du dernier paquet relayé

**Branche `etape-5`, §4.5 du TP.** Le relais se sert du couple **adresse source et numéro de séquence** pour reconnaître une copie.

## Points importants

- B compare le paquet reçu à son dernier couple relayé. La copie est écartée à la réémission si les deux champs correspondent. La réception peut quand même apparaître à l’écran.
- B remplace le couple mémorisé lorsque SimpleWiNo confirme l’émission MAC. Un échec de relais laisse le dernier couple en mémoire.
- L’historique contient une seule entrée. Une ancienne copie peut donc être relayée après qu’un autre couple a pris sa place.
- La commande `r` permet de rejouer le dernier paquet réseau. SimpleWiNo lui attribue une nouvelle séquence MAC pour que la copie parvienne au filtre réseau de B.

## Vérification

Sur A, envoyer `e`, puis attendre `Relais confirme` sur B. Depuis A, saisir `r` et vérifier que B écrit `Doublon ignore par le relais`. Envoyer à nouveau `e` pour voir B relayer un nouveau numéro. Le test simulé a vérifié la comparaison et la conservation de la mémoire en cas d’échec.

[Voir le code](https://github.com/mydraa/SAE32-part2/blob/etape-5/etape_5/etape_5.ino) · [Installation et tests](https://github.com/mydraa/SAE32-part2/blob/etape-5/etape_5/README.md) · [Sommaire](../README.md)
