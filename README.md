# SAE32 — Partie 2

Ce projet met en place un routage par inondation sur des **M5Stack Core ESP32** avec des modules **RF95**. Les six étapes suivent le TP *SAE 3.2 — couche réseau*, du premier message à la détection des doublons sur dix paquets.

## Les six étapes

Chaque fiche explique ce qui a été ajouté, les points à comprendre et le résultat attendu sur les cartes.

| Étape | Ce qui a été fait | Branche |
| --- | --- | --- |
| [1 · Adressage multicast](docs/etape-1.md) | Diffuser un message et l’afficher sur les cartes du bon groupe. | [`etape-1`](https://github.com/mydraa/SAE32-part2/tree/etape-1/etape_1) |
| [2 · Relais radio](docs/etape-2.md) | Faire retransmettre le paquet par une carte relais. | [`etape-2`](https://github.com/mydraa/SAE32-part2/tree/etape-2/etape_2) |
| [3 · TTL](docs/etape-3.md) | Limiter la propagation du paquet en comptant les sauts. | [`etape-3`](https://github.com/mydraa/SAE32-part2/tree/etape-3/etape_3) |
| [4 · Source et séquence](docs/etape-4.md) | Identifier la source initiale et numéroter ses envois. | [`etape-4`](https://github.com/mydraa/SAE32-part2/tree/etape-4/etape_4) |
| [5 · Dernier doublon](docs/etape-5.md) | Écarter une copie du dernier paquet relayé. | [`etape-5`](https://github.com/mydraa/SAE32-part2/tree/etape-5/etape_5) |
| [6 · Historique de dix paquets](docs/etape-6.md) | Filtrer les dix derniers couples relayés et utiliser un TTL décroissant. | [`etape-6`](https://github.com/mydraa/SAE32-part2/tree/etape-6/etape_6) |

## Utiliser le projet

1. Préparer deux M5Stack Core ESP32, leurs modules RF95 et deux câbles USB de données. Le test USB de l’étape 1 permet de vérifier chaque carte. [Installation et matériel](https://github.com/mydraa/SAE32-part2/blob/etape-1/etape_1/README.md)
2. Choisir la branche de l’étape à reproduire. Le croquis et les instructions de la branche sont dans le dossier `etape_N`. Pour tester la version la plus avancée, prendre `etape-6`.
3. Ouvrir la racine du dépôt dans PlatformIO, qui charge les bibliothèques du TP. Le README de la branche indique aussi la procédure avec l’IDE Arduino et les réglages à appliquer à chaque carte.

Ces commandes téléchargent directement la version de l’étape 6 sur un nouveau poste.

```bash
git clone --branch etape-6 https://github.com/mydraa/SAE32-part2.git
cd SAE32-part2
```

Les six croquis ont été compilés pour le M5Stack Core ESP32 et leur logique a été testée en simulation. Les démonstrations radio sur les cartes restent à valider.
