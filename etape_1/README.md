# Étape 1 — Envoyer un message à un groupe

Cette étape correspond au §4.1 du TP *SAE 3.2 — couche réseau*. La première vidéo montre comment un message pourra atteindre un nœud éloigné. Ici, on réalise le premier saut. Une carte diffuse `Bonjour` à ses voisins radio et chaque voisin lit l’adresse de groupe pour décider s’il affiche le texte. Le relais commence à l’étape 2.

## Préparer les cartes

1. Préparer deux M5Stack ESP32 à portée directe avec les modules radio du TP et des câbles USB de données. Dans l’IDE Arduino, sélectionner le modèle exact de la carte et son port USB.
2. Installer les versions de SimpleWiNo et de RadioHead adaptées au montage du labo. Pour une archive ZIP, utiliser **Croquis → Inclure une bibliothèque → Ajouter la bibliothèque .ZIP**. Les dépôts indiqués dans le support sont [SimpleWiNo](https://github.com/winocc/SimpleWiNo) et [RadioHead](https://github.com/winocc/RadioHead).
3. Vérifier d’abord que l’exemple radio du labo communique entre les deux cartes. Le support en ligne utilise un pilote RF22. Le modèle du module et son câblage sur vos M5Stack restent à confirmer sur le montage du TP. Conserver la configuration radio et le canal qui fonctionnent sur les deux cartes.
4. Ouvrir [etape_1.ino](etape_1.ino). Garder `ADRESSE_NOEUD = 0x0001` pour A, puis cliquer sur **Vérifier** et **Téléverser**. Pour B, sélectionner son port, passer l’adresse à `0x0002` et téléverser le même croquis. Garder `PAN = 0x0032` et `GROUPE = 0x1234` sur les deux cartes. Ces valeurs sont des exemples pour la démonstration.

## Format et traitement

| Position dans le paquet réseau | Contenu |
| --- | --- |
| Octets 0 et 1 | Adresse multicast sur 16 bits, écrite et lue avec SimpleWiNo |
| À partir de l’octet 2 | Texte du message (7 octets pour `Bonjour`) |

**Émission.** À la saisie de `e`, écrire l’adresse du groupe, ajouter le texte, puis confier les 9 octets à SimpleWiNo avec l’adresse de diffusion MAC `0xFFFF`.

**Réception.** Si le paquet contient au moins deux octets, lire l’adresse de groupe. Si elle correspond au groupe local, afficher les octets qui suivent. Sinon, ignorer le paquet.

```mermaid
sequenceDiagram
    participant A as A (groupe 0x1234)
    participant B as B (groupe 0x1234)
    participant C as C (autre groupe, facultatif)
    Note over A: Saisie de e
    A->>B: Même diffusion MAC 0xFFFF
    A->>C: Même diffusion MAC 0xFFFF
    Note over B: Affiche « Recu : Bonjour »
    Note over C: Ignore le paquet
```

## Démonstration avec deux cartes

1. Ouvrir un moniteur série par carte à **115200 bauds**. Sur A, saisir `e` puis valider. Sur B, vérifier que la ligne `Recu : Bonjour` apparaît une fois.
2. Saisir `e` sur B. La même ligne doit apparaître sur A. Chaque carte peut donc émettre et recevoir avec le même programme.
3. Sur B, changer uniquement `GROUPE` en `0x1235`, téléverser et rouvrir le moniteur. Envoyer depuis A. B doit rester silencieuse. Remettre B dans le groupe `0x1234` et recommencer pour vérifier que l’affichage revient.

**Vérification effectuée sur PC.** Un essai avec un port série et une radio simulés a vérifié le paquet de 9 octets, son envoi à `0xFFFF`, l’affichage dans le bon groupe et le rejet des paquets trop courts ou adressés à un autre groupe. La compilation pour votre modèle de M5Stack et l’échange radio entre cartes restent à valider au labo.
