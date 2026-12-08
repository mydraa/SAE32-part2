# Étape 1 — Diffuser un message à un groupe

**Branche `etape-1`, §4.1 du TP.** Une carte envoie directement un message aux autres cartes à portée. Seules celles du groupe choisi l’affichent.

## Points importants

- Le paquet réseau commence par l’adresse multicast sur **2 octets**, suivie du texte. Saisir `e` au moniteur série crée un paquet contenant `Bonjour`.
- SimpleWiNo envoie la trame à l’adresse de diffusion MAC `0xFFFF`. L’adresse multicast à l’intérieur du paquet sert à décider si le message est destiné au groupe local.
- L’écran indique le numéro de la carte, le groupe, le dernier envoi demandé et le dernier message accepté.
- Deux croquis complémentaires permettent de tester la liaison USB et d’observer les trames RF95.

## Vérification

Avec A et B dans le groupe `0x1234`, envoyer `e` depuis A. B doit afficher `Bonjour`. Passer B au groupe `0x1235` et refaire l’envoi. B doit ignorer ce message. Le filtrage a été vérifié en simulation.

[Voir le code](https://github.com/mydraa/SAE32-part2/blob/etape-1/etape_1/etape_1.ino) · [Installation et tests](https://github.com/mydraa/SAE32-part2/blob/etape-1/etape_1/README.md) · [Sommaire](../README.md)
