# Projet Crash Tech

Programme en langage C permettant d'analyser les données d'accidents de la route en France (**2005–2024**) à partir d'un fichier CSV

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

* **`YEAR_DATA`** : statistiques par année, accidents uniques, gravité des victimes (+bonus)
* **`AGE_DATA`** : statistiques sur l'âge, répartitions (genre, type d'usager) et pyramides des âges (+bonus)
* **`CRASH_DATA`** : stockage des accidents dans un arbre AVL et recherche par année et collision_id 
* **`DEAD_SEAT`** : part des décès à la place passager avant (bonus)

## Architecture du projet

```text
.
├── Makefile
├── README.md
├── docs/
│   ├── Rapport_B.pdf
├── include/
│   ├── csv_reader.h
│   ├── year_data.h
│   ├── age_data.h
│   ├── crash_data.h
│   └── dead_seat.h
└── src/
    ├── main.c
    ├── csv_reader.c
    ├── year_data.c
    ├── age_data.c
    ├── crash_data.c
    └── dead_seat.c
```

### Détail des modules

* **`main.c`** : vérification des arguments et lancement du mode choisi
* **`csv_reader.h` / `csv_reader.c`** : lecture du fichier CSV ligne par ligne et calcul de l'âge
* **`year_data.h` / `year_data.c`** : statistiques annuelles (2005–2024), gestion des doublons de collision_id et menu
* **`age_data.h` / `age_data.c`** : stats par âge, filtres et pyramides des âges
* **`crash_data.h` / `crash_data.c`** : arbre AVL des accidents, listes chaînées de véhicules/victimes et consultation
* **`dead_seat.h` / `dead_seat.c`** : calcul lié à la place passager avant
* **`Makefile`** : compilation et nettoyage
