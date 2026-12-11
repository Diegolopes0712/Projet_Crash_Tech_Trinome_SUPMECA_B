# Projet Crash Tech

Programme en langage C permettant d'analyser les données d'accidents de la route en France (**2005–2024**) à partir d'un fichier CSV.

## Compilation

```bash
make
 ```
## Nettoyer les fichiers compilés 

```bash
make clean
```

## Utilisation

```bash
./crashTech <MODE> <fichier.csv>
```

## Modes disponibles

**`YEAR_DATA`** : statistiques par année (2005–2024), accidents uniques, gravité des victimes, menu interactif et bonus meilleure/pire année.

**`AGE_DATA`** : statistiques sur l'âge, répartitions (genre, type d'usager) et pyramides des âges.
**`CRASH_DATA`** : stockage des accidents dans un arbre AVL (véhicules et victimes) et recherche par année et collision_id.
**`DEAD_SEAT`** : part des décès à la place passager avant (bonus).

