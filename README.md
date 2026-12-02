La forêt et la lumière

## Enjeu du projet

L'objectif est de simuler en C la croissance d'une forêt en 2D où les arbres se font concurrence pour accéder à la lumière.

Chaque arbre pousse saison après saison à partir de ses bourgeons, de façon aléatoire mais reproductible (à partir d'une graine). Quand plusieurs arbres sont plantés côte à côte, leurs rameaux filtrent la lumière qui descend du ciel : un arbre qui prend un peu d'avance fait de l'ombre à ses voisins et ralentit, voire bloque, leur croissance.

Au-delà de la simulation et des structures de données (arbres n-aires, files, grilles 2D, parcours en largeur et en profondeur), l'enjeu de la dernière partie est statistique : en lançant des centaines de forêts, on observe ce que produit cette compétition à grande échelle. Par exemple, la hauteur finale (la cime) des arbres pris un par un forme deux groupes bien séparés (les arbres restés bloqués à l'ombre en bas, et ceux qui ont réussi à passer au-dessus), alors que la moyenne des cimes calculée forêt par forêt retrouve une courbe en cloche centrée autour de 53 m.

## Déroulé en 3 parties

### Partie 1 — Un arbre en pleine lumière
- Représentation d'un arbre par des rameaux (`t_rameau`), chaque rameau pouvant donner de 0 à 3 fils.
- Gestion des bourgeons actifs avec une file chaînée (`queue.c`) pour faire pousser l'arbre saison par saison (`croissance.c`, `croissance_step.c`).
- Dessin et animation de l'arbre en SVG (`utils/src/dessin.c`).
- Sauvegarde et relecture d'un arbre au format texte grâce à un parcours en largeur (`sauver_arbre.c`).

### Partie 2 — La forêt et la lumière
- Mesures récursives sur chaque arbre : nombre de rameaux, hauteur, cime, étendue horizontale (`xmin`/`xmax`), nombre de bourgeons (`arbre_foret.c`).
- Mise en place d'une forêt de `K` arbres espacés de `E` (avec bouclage horizontal modulo `C = K * E` pour éviter les effets de bord) dans `foret.c`.
- Calcul de deux grilles 2D : l'occupation (nombre d'extrémités par case) et la lumière, calculée colonne par colonne du haut vers le bas (chaque extrémité absorbe une fraction `A` de la lumière restante).
- Adaptation de la pousse à la lumière reçue (`croissance_lumiere.c`) : plus un bourgeon est à l'ombre, moins il a de chances de pousser et de se ramifier (en dessous de `0.15`, il reste en dormance).
- Sauvegarde d'une forêt complète (`sauver_foret.c`).

### Partie 3 — Campagnes de simulations et analyse statistique
- Exécution automatisée de `R` forêts successives en ligne de commande (`campagne.c`, cible `p3_etape_1`), avec export dans deux fichiers CSV (`*_arbres.csv` et `*_forets.csv`).
- Outil d'analyse générique de fichiers CSV (`statistiques.c`, cible `p3_etape_3`) : calcul de la moyenne, écart-type, min/max, médiane, quartiles, asymétrie, et génération d'un histogramme dans le terminal et en SVG.
- Les résultats et interprétations des campagnes sont détaillés dans `Rapport_Partie3_SC1_hazem_malik_malak.pdf`.

## Organisation du dépôt

```text
.
├── CMakeLists.txt          # Cibles de la partie 1 + cible soutenance
├── cmake/
│   ├── partie2.cmake       # Cibles de la partie 2 (p2_etape_1 à p2_etape_6)
│   └── partie3.cmake       # Cibles de la partie 3 (p3_etape_1 à p3_etape_3)
├── include/                # En-têtes (.h) des 3 parties
├── src/                    # Implémentations (.c) et programmes main_*
├── utils/                  # Utilitaires fournis (aléatoire, dessin SVG, lecture d'arbre)
├── data/                   # Fichiers d'arbres/forêts et CSV de test
├── output/                 # Fichiers générés (SVG, txt, CSV)
└── Rapport_Partie3_SC1_hazem_malik_malak.pdf
```

## Compilation

Le projet est écrit en C11 et se compile avec CMake (ou directement depuis CLion) :

```bash
cmake -S . -B build
cmake --build build
```

Les exécutables créés correspondent aux étapes du sujet :
- Partie 1 : `etape_1`, `etape_2`, `etape_4`, `foret`
- Partie 2 : `p2_etape_1` à `p2_etape_6`
- Partie 3 : `p3_etape_1`, `p3_etape_2`, `p3_etape_3`
- Soutenance : `soutenance` (regroupe les modules des trois parties)

## Exemples d'utilisation (Partie 3)

Lancer une campagne de 40 forêts de 50 arbres sur 120 saisons :

```bash
./build/p3_etape_1 --K 50 --E 3 --A 0.25 --S 120 --R 40 --graine 101 --sortie output/C1
```

Options disponibles pour `p3_etape_1` :
- `--K` : nombre d'arbres par forêt (défaut : `50`)
- `--E` : écartement entre arbres (défaut : `3`)
- `--A` : absorption de lumière par rameau (défaut : `0.25`)
- `--S` : nombre de saisons (défaut : `120`)
- `--R` : nombre de forêts simulées (défaut : `1`)
- `--graine` : graine de départ (défaut : `1`)
- `--identique` : tous les pieds démarrent à la même hauteur `1.0` (sinon tirée entre `0.5` et `1.5`)
- `--sortie` : préfixe des fichiers CSV de sortie (défaut : `output/campagne`)

Analyser une colonne des résultats et générer l'histogramme SVG :

```bash
./build/p3_etape_3 output/C1_arbres.csv cime 24 output/C1_cime.svg
./build/p3_etape_3 output/C1_forets.csv cime_moy 10 output/C1_cime_moy.svg
```
