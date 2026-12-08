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
| 0 | Quitter le menu. |

### Utilisation des filtres

Après avoir sélectionné l'option 6, choisir un genre et un type d'usager :

| Valeur | Genre | Type d'usager |
| --- | --- | --- |
| 0 | Tous | Tous |
| 1 | Hommes | Conducteurs |
| 2 | Femmes | Passagers |
| 3 | Non applicable | Piétons |

Par exemple, saisir successivement `6`, `2` et `3` pour afficher la pyramide des âges des femmes piétonnes.

Les pourcentages de la pyramide filtrée sont calculés par rapport à l'ensemble des personnes correspondant aux filtres sélectionnés. L'échelle est dynamique : l'âge le plus représenté correspond à 50 caractères `#`. Un âge dont l'effectif est non nul est représenté par au moins un `#`, même si son pourcentage est inférieur à l'unité de l'échelle. Un âge dont l'effectif est nul ne comporte aucun `#`.

### Traitement des données

L'âge est calculé par différence entre l'année de l'accident et l'année de naissance. Seuls les enregistrements dont l'âge, le genre et le type d'usager sont valides sont retenus dans AGE_DATA. Le lecteur CSV considère notamment les âges de 0 à 120 ans comme admissibles, sous réserve de ses autres contrôles.

### Fichiers du module

- `AGE_DATA.c` : gestion de la liste chaînée, calculs statistiques et affichages.
- `AGE_DATA.h` : structure de données et prototypes des fonctions publiques.
- `csv_reader.c` et `csv_reader.h` : lecture du fichier CSV (module commun).
- `main.c` : sélection du mode d'exécution.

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
