# Étape 4 — Identifier la source et le paquet

**Branche `etape-4`, §4.4 du TP.** On ajoute un identifiant qui distingue les envois d’une même carte, même lorsqu’ils contiennent le même texte.

## Points importants

- Après l’adresse multicast et le TTL, l’en-tête ajoute **2 octets** pour l’adresse source et **1 octet** pour le numéro de séquence. Le texte commence à l’octet d’indice 6.
- Chaque carte numérote les paquets qu’elle crée de `0` à `255`. Le compteur revient à `0` après `255` et au redémarrage.
- B change le TTL au relais et conserve la source initiale et le numéro. Dans la copie, l’adresse MAC de la trame peut être celle de B (`0002`) alors que la source du paquet reste A (`0001`).
- L’écran indique la source après `S` et la séquence après `#`. L’étape 5 utilise ce couple pour filtrer les doublons.

## Vérification

Envoyer deux fois `e` depuis A après son démarrage. B doit afficher `S0001 #0`, puis `S0001 #1`. Sur A, la copie relayée doit associer `MAC=0002` à `SRC=0001`. La conservation des champs et le retour du compteur à zéro ont été vérifiés en simulation.

[Voir le code](https://github.com/mydraa/SAE32-part2/blob/etape-4/etape_4/etape_4.ino) · [Installation et tests](https://github.com/mydraa/SAE32-part2/blob/etape-4/etape_4/README.md) · [Sommaire](../README.md)
