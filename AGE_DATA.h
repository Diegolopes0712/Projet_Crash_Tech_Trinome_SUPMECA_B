#ifndef AGE_DATA_H
#define AGE_DATA_H

typedef struct Chainon {
    int age;
    int hc, hp, hpt, fc, fp, fpt;
    struct Chainon* suivant;
} Chainon;

Chainon* creerChainon(int age);
Chainon* rechercherAge(Chainon* pliste, int age);
void mettreAJourStatistiques(Chainon* p, int gender, int user_type);
Chainon* ajouterVictime(Chainon* pliste, int age, int gender, int user_type);
void afficherStatistiques(Chainon* pliste);
void libererListe(Chainon* pliste);
int totalVictimes(Chainon* p);
int totalHommes(Chainon* p);
int totalFemmes(Chainon* p);
int totalConducteurs(Chainon* p);
int totalPassagers(Chainon* p);
int totalPietons(Chainon* p);
float calculerPourcentage(int nombre, int total);
int totalVictimesListe(Chainon* pliste);
int totalHommesListe(Chainon* pliste);
int totalFemmesListe(Chainon* pliste);
int totalConducteursListe(Chainon* pliste);
int totalPassagersListe(Chainon* pliste);
int totalPietonsListe(Chainon* pliste);
void afficherPourcentagesAges(Chainon* pliste);
void afficherPourcentagesSexes(Chainon* pliste);
void afficherPourcentagesUsagers(Chainon* pliste);
int agePlusRepresente(Chainon* pliste);
int ageMoinsRepresente(Chainon* pliste);
int ageMinimum(Chainon* pliste);
int ageMaximum(Chainon* pliste);
int amplitudeAge(Chainon* pliste);
int nombreAgesDistincts(Chainon* pliste);
float ageMoyen(Chainon* pliste);
float ageMedian(Chainon* pliste);
float ecartTypeAge(Chainon* pliste);
void afficherStatistiquesGlobales(Chainon* pliste);
void afficherBilanAge(Chainon* pliste);
int totalVictimesFiltrees(Chainon* pliste, int gender, int user_type);
void afficherPyramideFiltree(Chainon* pliste, int gender, int user_type);
void afficherPyramideAges(Chainon* pliste);
void menuAgeData(Chainon* pliste);
Chainon* chargerAgeData(const char* filepath);
int maximumVictimesFiltrees(Chainon* pliste, int gender, int user_type);

#endif

