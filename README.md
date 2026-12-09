# Projet_Crash_Tech_Binome_SUPMECA_B

## Présentation du projet

Crash Tech est un programme écrit en langage C permettant d'analyser des données d'accidents de la route à partir d'un fichier CSV.

Le projet prévoit trois modes d'analyse : `YEAR_DATA`, `AGE_DATA` et `CRASH_DATA`.

## Prérequis

- Un environnement Linux avec GCC et Make.
- Un fichier CSV respectant le format attendu par le lecteur CSV du projet.

## Compilation

Depuis le dossier contenant le Makefile et les fichiers sources, exécuter :

```bash
make
```

Cette commande génère l'exécutable `crashTech`.

## Exécution

La syntaxe générale est :

```bash
./crashTech MODE fichier.csv
```

Remplacer `MODE` par le mode souhaité et `fichier.csv` par le chemin du fichier de données.

## Mode AGE_DATA

Ce mode analyse la répartition par âge des personnes impliquées dans les accidents. Les données sont stockées dans une liste chaînée triée par âge, chaque chaînon regroupant les effectifs par genre et type d'usager.

Pour lancer ce mode avec le fichier `data.csv` :

```bash
./crashTech AGE_DATA data.csv
```

### Menu interactif

| Choix | Fonctionnalité |
| --- | --- |
| 1 | Statistiques globales : effectifs et pourcentages par genre et type d'usager. |
| 2 | Bilan des âges : effectif total, nombre d'âges distincts, minimum, maximum, amplitude, moyenne, médiane, écart-type et âges les plus et les moins représentés. |
| 3 | Pyramide des âges globale. |
| 4 | Répartition des hommes et des femmes pour chaque âge. |
| 5 | Répartition des conducteurs, passagers et piétons pour chaque âge. |
| 6 | Pyramide des âges avec filtres. |
| 7 | Pyramide des âges par tranches personnalisables, avec filtres. |
| 0 | Quitter le menu. |

### Utilisation des filtres

Les options 6 et 7 permettent de choisir un genre et un type d'usager. Pour l'option 7, il faut préalablement choisir la largeur des tranches d'âge.

| Valeur | Genre | Type d'usager |
| --- | --- | --- |
| 0 | Tous | Tous |
| 1 | Hommes | Conducteurs |
| 2 | Femmes | Passagers |
| 3 | Non applicable | Piétons |

Par exemple, saisir successivement `6`, `2` et `3` pour afficher la pyramide des âges des femmes piétonnes.

Les pourcentages de la pyramide filtrée sont calculés par rapport à l'ensemble des personnes correspondant aux filtres sélectionnés. L'échelle est dynamique : l'âge le plus représenté correspond à 50 caractères `#`. Un âge dont l'effectif est non nul est représenté par au moins un `#`, même si son pourcentage est inférieur à l'unité de l'échelle. Un âge dont l'effectif est nul ne comporte aucun `#`.

### Bonus AGE_DATA : pyramide par tranches d'âge

L'option 7 permet d'afficher une pyramide des âges regroupés par tranches personnalisables.

L'utilisateur peut :

- Choisir une largeur de tranche comprise entre 1 et 121 ans.
- Filtrer les données par genre.
- Filtrer les données par type d'usager.
- Combiner les deux filtres.

Les tranches commencent à 0 an et ne se chevauchent pas. La tranche la plus représentée correspond à une barre de 50 caractères `#`. Toute tranche contenant au moins une victime possède au minimum un caractère `#`.

Les pourcentages sont calculés par rapport à l'effectif total correspondant aux filtres sélectionnés.

**Exemples d'utilisation :**

| Choix | Largeur | Genre | Usager | Résultat |
| --- | --- | --- | --- | --- |
| 7 | 10 | 0 | 0 | Pyramide globale par tranches de 10 ans |
| 7 | 5 | 2 | 1 | Pyramide des femmes conductrices par tranches de 5 ans |
| 7 | 20 | 1 | 3 | Pyramide des hommes piétons par tranches de 20 ans |

Les largeurs incorrectes, les filtres invalides et les saisies non numériques sont détectés et signalés à l'utilisateur.

### Traitement des données

L'âge est calculé par différence entre l'année de l'accident et l'année de naissance. Seuls les enregistrements dont l'âge, le genre et le type d'usager sont valides sont retenus dans AGE_DATA. Le lecteur CSV considère notamment les âges de 0 à 120 ans comme admissibles, sous réserve de ses autres contrôles. Les années de naissance antérieures à 1900 sont également exclues.

### Fichiers du module

- `AGE_DATA.c` : gestion de la liste chaînée, calculs statistiques et affichages.
- `AGE_DATA.h` : structure de données et prototypes des fonctions publiques.
- `csv_reader.c` et `csv_reader.h` : lecture du fichier CSV (module commun).
- `main.c` : sélection du mode d'exécution.

### Tests et validation du module AGE_DATA

Le module AGE_DATA a été testé sur le fichier CSV complet ainsi que sur différents cas particuliers.

Les résultats statistiques ont été comparés à ceux obtenus indépendamment à l'aide de scripts Python.

| Test | Résultat |
| --- | --- |
| Vérification des 15 indicateurs statistiques | Conforme |
| Pyramide par tranches de 10 ans sans filtre | Conforme |
| Pyramide par tranches de 5 ans avec deux filtres | Conforme |
| Largeur minimale de 1 an | Conforme |
| Largeur maximale de 121 ans | Conforme |
| Largeurs invalides | Erreurs détectées |
| Filtres invalides | Erreurs détectées |
| Saisies non numériques | Erreurs détectées |

Le traitement du fichier complet permet de retenir 2 870 202 personnes dans le module AGE_DATA.

Les pourcentages affichés par les pyramides par tranches d'âge correspondent aux résultats des scripts Python, à deux décimales près, après application des mêmes critères de sélection des données.

## Mode YEAR_DATA

<!-- Section à compléter par le responsable du mode après intégration. -->
Documentation à compléter.

## Mode CRASH_DATA

<!-- Section à compléter par le responsable du mode après intégration. -->
Documentation à compléter.

## Nettoyage

Pour supprimer l'exécutable généré par la compilation :

```bash
make clean
```

Pour recompiler après le nettoyage :

```bash
make
```
