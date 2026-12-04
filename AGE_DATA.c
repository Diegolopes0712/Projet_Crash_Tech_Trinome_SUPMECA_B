#include"AGE_DATA.h"
#include"csv_reader.h"
#include<stdio.h>
#include<stdlib.h>
#include<math.h> 
#include<string.h>

static int victimesFiltreesAge(Chainon* p, int gender, int user_type) { //Compter les victimes d'un âge selon les filtres.
    if (gender < 0 || gender > 2 || user_type < 0 || user_type > 3) {
       return 0;
    }
    int total = 0;
    if (gender == 0 || gender == 1) {
        if (user_type == 0 || user_type == 1) total += p->hc;
        if (user_type == 0 || user_type == 2) total += p->hp;
        if (user_type == 0 || user_type == 3) total += p->hpt;
    }
    if (gender == 0 || gender == 2) {
        if (user_type == 0 || user_type == 1) total += p->fc;
        if (user_type == 0 || user_type == 2) total += p->fp;
        if (user_type == 0 || user_type == 3) total += p->fpt;
    }
    return total;
}

Chainon* creerChainon(int age) {
    Chainon* p = calloc(1, sizeof *p);
    if (p != NULL) p->age = age;
    return p;
}

Chainon* rechercherAge(Chainon* pliste, int age) { //Rechercher un chainon correspondant à un âge donné.
    while (pliste != NULL && pliste->age != age) pliste = pliste->suivant;
    return pliste;
}

void mettreAJourStatistiques(Chainon* p, int gender, int user_type) { //Mettre à jour les statistiques d'un chainon.
    if (gender == 1) {
        if (user_type == 1) p->hc++;
        else if (user_type == 2) p->hp++;
        else if (user_type == 3) p->hpt++;
    } else if (gender == 2) {
        if (user_type == 1) p->fc++;
        else if (user_type == 2) p->fp++;
        else if (user_type == 3) p->fpt++;
    }
}

Chainon* ajouterVictime(Chainon* pliste, int age, int gender, int user_type) {
    Chainon *precedent = NULL, *courant = pliste;
    //Rechercher la position d insertion dans la liste triée.
    while (courant != NULL && courant->age < age) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant != NULL && courant->age == age) {
        mettreAJourStatistiques(courant, gender, user_type);
        return pliste;
    }
    //Creer un chainon uniquement si cet age est absent.
    Chainon* nouveau = creerChainon(age);
    if (nouveau == NULL) return pliste;
    mettreAJourStatistiques(nouveau, gender, user_type);
    nouveau->suivant = courant;
    if (precedent == NULL) return nouveau;
    precedent->suivant = nouveau;
    return pliste;
}

void afficherStatistiques(Chainon* pliste) {
    for (Chainon* p = pliste; p != NULL; p = p->suivant)
        printf("%d ans : HC=%d HP=%d HPT=%d FC=%d FP=%d FPT=%d\n", p->age,p->hc,p->hp,p->hpt,p->fc,p->fp,p->fpt);
}

void libererListe(Chainon* pliste) { //Libérer toute la liste.
    while (pliste != NULL) {
        Chainon* suivant = pliste->suivant;
        free(pliste);
        pliste = suivant;
    }
}

int totalVictimes(Chainon* p) {
    return p->hc+p->hp+p->hpt+p->fc+p->fp+p->fpt;
}

int totalHommes(Chainon* p) {
    return p->hc+p->hp+p->hpt;
}

int totalFemmes(Chainon* p) {
    return p->fc+p->fp+p->fpt;
}

int totalConducteurs(Chainon* p) {
    return p->hc+p->fc;
}

int totalPassagers(Chainon* p) {
    return p->hp+p->fp;
}

int totalPietons(Chainon* p) {
    return p->hpt+p->fpt;
}

float calculerPourcentage(int nombre, int total) {
    if (total == 0) return 0.0f;
    return (float)nombre / total * 100;
}

int totalVictimesListe(Chainon* pliste) {
    int total = 0;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) total += totalVictimes(p);
    return total;
}

int totalHommesListe(Chainon* pliste) {
    int total = 0;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) total += totalHommes(p);
    return total;
}

int totalFemmesListe(Chainon* pliste) {
    int total = 0;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) total += totalFemmes(p);
    return total;
}

int totalConducteursListe(Chainon* pliste) {
    int total = 0;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) total += totalConducteurs(p);
    return total;
}

int totalPassagersListe(Chainon* pliste) {
    int total = 0;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) total += totalPassagers(p);
    return total;
}

int totalPietonsListe(Chainon* pliste) {
    int total = 0;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) total += totalPietons(p);
    return total;
}

void afficherPourcentagesAges(Chainon* pliste) {
    int total = totalVictimesListe(pliste);
    for (Chainon* p = pliste; p != NULL; p = p->suivant)
        printf("%d ans : %.2f %%\n", p->age, calculerPourcentage(totalVictimes(p), total));
}

void afficherPourcentagesSexes(Chainon* pliste) {
    for (Chainon* p = pliste; p != NULL; p = p->suivant) {
        int total = totalVictimes(p);
        printf("%d ans : ", p->age);
        printf("Hommes : %.2f %%  ", calculerPourcentage(totalHommes(p), total));
        printf("Femmes : %.2f %%  ", calculerPourcentage(totalFemmes(p), total));
        printf("\n");
    }
}

void afficherPourcentagesUsagers(Chainon* pliste) {
    for (Chainon* p = pliste; p != NULL; p = p->suivant) {
        int total = totalVictimes(p);
        printf("%d ans : ", p->age);
        printf("Conducteurs : %.2f %%  ", calculerPourcentage(totalConducteurs(p), total));
        printf("Passagers : %.2f %%  ", calculerPourcentage(totalPassagers(p), total));
        printf("Pietons : %.2f %%  ", calculerPourcentage(totalPietons(p), total));
        printf("\n");
    }
}

int agePlusRepresente(Chainon* pliste) {
    if (pliste == NULL) return -1;
    Chainon* meilleur = pliste;
    for (Chainon* p = pliste->suivant; p != NULL; p = p->suivant)
        if (totalVictimes(p) > totalVictimes(meilleur)) meilleur = p;
    return meilleur->age;
}

int ageMoinsRepresente(Chainon* pliste) {
    if (pliste == NULL) return -1;
    Chainon* meilleur = pliste;
    for (Chainon* p = pliste->suivant; p != NULL; p = p->suivant)
        if (totalVictimes(p) < totalVictimes(meilleur)) meilleur = p;
    return meilleur->age;
}

int ageMinimum(Chainon* pliste) {
    return pliste == NULL ? -1 : pliste->age;
}

int ageMaximum(Chainon* pliste) {
    if (pliste == NULL) return -1;
    while (pliste->suivant != NULL) pliste = pliste->suivant;
    return pliste->age;
}

int amplitudeAge(Chainon* pliste) { //Calcul de l'âge entre l'âge minimum et l'âge maximum.
    if (pliste == NULL) return -1;
    return ageMaximum(pliste) - ageMinimum(pliste);
}

int nombreAgesDistincts(Chainon* pliste) {
    int total = 0;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) total++;
    return total;
}

float ageMoyen(Chainon* pliste) {
    long long somme = 0;
    int total = totalVictimesListe(pliste);
    if (total == 0) return -1.0f;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) somme += (long long)p->age * totalVictimes(p);
    return (float)somme / total;
}

float ageMedian(Chainon* pliste) {
    int total = totalVictimesListe(pliste);
    if (total == 0) return -1.0f;
    //Identifier la ou les positions centrales selon la parité.
    int position1 = 0, position2 = 0, position = 0;
    if (total % 2 == 0) {
        position1 = total / 2;
        position2 = total / 2 + 1;
    } else {
        position = total / 2 + 1;
    }
    //Parcourir les effectifs cumulés pour retrouver les âges centraux.
    int cumul = 0, age1 = -1, age2 = -1;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) {
        cumul += totalVictimes(p);
        if (total % 2 == 1 && cumul >= position) return p->age;
        if (total % 2 == 0 && age1 == -1 && cumul >= position1) age1 = p->age;
        if (total % 2 == 0 && age2 == -1 && cumul >= position2) {
            age2 = p->age;
            return (age1 + age2) / 2.0f;
        }
    }
    return -1.0f;
}

float ecartTypeAge(Chainon* pliste) {
    int total = totalVictimesListe(pliste);
    if (total == 0) return -1.0f;
    float moyenne = ageMoyen(pliste), somme = 0.0f;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) {
        float ecart = moyenne - p->age;
        somme += ecart * ecart * totalVictimes(p);
    }
    return sqrtf(somme / total);
}

void afficherStatistiquesGlobales(Chainon* pliste) {
    int total = totalVictimesListe(pliste);
    printf("\n=== STATISTIQUES GLOBALES ===\nTotal : %d\n", total);
    int nHommes = totalHommesListe(pliste);
    printf("Hommes : %d (%.2f %%)\n", nHommes, calculerPourcentage(nHommes, total));
    int nFemmes = totalFemmesListe(pliste);
    printf("Femmes : %d (%.2f %%)\n", nFemmes, calculerPourcentage(nFemmes, total));
    int nConducteurs = totalConducteursListe(pliste);
    printf("Conducteurs : %d (%.2f %%)\n", nConducteurs, calculerPourcentage(nConducteurs, total));
    int nPassagers = totalPassagersListe(pliste);
    printf("Passagers : %d (%.2f %%)\n", nPassagers, calculerPourcentage(nPassagers, total));
    int nPietons = totalPietonsListe(pliste);
    printf("Pietons : %d (%.2f %%)\n", nPietons, calculerPourcentage(nPietons, total));
}

void afficherBilanAge(Chainon* pliste) {
    printf("\n=== BILAN DES AGES ===\n");
    printf("Total : %d\n", totalVictimesListe(pliste));
    printf("Ages distincts : %d\n", nombreAgesDistincts(pliste));
    printf("Minimum : %d\n", ageMinimum(pliste));
    printf("Maximum : %d\n", ageMaximum(pliste));
    printf("Amplitude : %d\n", amplitudeAge(pliste));
    printf("Moyenne : %.2f\n", ageMoyen(pliste));
    printf("Mediane : %.2f\n", ageMedian(pliste));
    printf("Ecart-type : %.2f\n", ecartTypeAge(pliste));
    printf("Age le plus represente : %d\n", agePlusRepresente(pliste));
    printf("Age le moins represente : %d\n", ageMoinsRepresente(pliste));
}

int totalVictimesFiltrees(Chainon* pliste, int gender, int user_type) {
    int total = 0;
    for (Chainon* p = pliste; p != NULL; p = p->suivant) total += victimesFiltreesAge(p, gender, user_type);
    return total;
}

void afficherPyramideFiltree(Chainon* pliste, int gender, int user_type) {
    int total = totalVictimesFiltrees(pliste, gender, user_type);
    if (total == 0) { printf("Aucune victime a analyser.\n"); return; }
    //L'âge le plus représenté fixe la longueur maximale de 50 caractères.
    float pourcentageMax = calculerPourcentage(maximumVictimesFiltrees(pliste, gender, user_type), totalVictimesFiltrees(pliste, gender, user_type));
    float echelle = (float)pourcentageMax/50;
    printf("\n=== PYRAMIDE DES AGES (1 # = %.3f %%) ===\n",echelle);
    for (Chainon* p = pliste; p != NULL; p = p->suivant) {
        float pourcentageVictimes = calculerPourcentage(victimesFiltreesAge(p, gender, user_type), total);
        int nombreBarres = (pourcentageVictimes/pourcentageMax)*50;
        //Garder une barre visible pour tout effectif non nul.
        if(victimesFiltreesAge(p,gender,user_type)>=1 && nombreBarres==0){
          nombreBarres = 1;
        }
        printf("%3d ans | ", p->age);
        for (int i = 0; i < nombreBarres; i++) printf("#");
        printf(" %.2f %%\n", pourcentageVictimes);
    }
}

void afficherPyramideAges(Chainon* pliste) {
    afficherPyramideFiltree(pliste, 0, 0);
}

void menuAgeData(Chainon* pliste) {
    int choix, gender, user_type;
    do {
        printf("\n=== AGE_DATA ===\n1. Statistiques globales\n2. Bilan des ages\n3. Pyramide des ages\n4. Statistiques par genre\n5. Statistiques par usager\n6. Pyramide filtree\n0. Quitter\nChoix : ");
        if (scanf("%d", &choix) != 1) { printf("Mauvaise saisie !\n"); return; }
        switch (choix) {
            case 1: afficherStatistiquesGlobales(pliste); break;
            case 2: afficherBilanAge(pliste); break;
            case 3: afficherPyramideAges(pliste); break;
            case 4: afficherPourcentagesSexes(pliste); break;
            case 5: afficherPourcentagesUsagers(pliste); break;
            case 6:
                printf("Genre (0 Tous, 1 Hommes, 2 Femmes) : ");
                if (scanf("%d", &gender) != 1) { printf("Mauvaise saisie !\n"); return; }
                printf("Usager (0 Tous, 1 Conducteurs, 2 Passagers, 3 Pietons) : ");
                if (scanf("%d", &user_type) != 1) { printf("Mauvaise saisie !\n"); return; }
                if (gender < 0 || gender > 2 || user_type < 0 || user_type > 3) { printf("Filtres invalides.\n"); break; }
                afficherPyramideFiltree(pliste, gender, user_type); break;
            case 0: printf("Fermeture du menu.\n"); break;
            default: printf("Choix invalide.\n"); break;
        }
    } while (choix != 0);
}

Chainon* chargerAgeData(const char* filepath) { //Lecture du fichier CSV et construction de la liste chainée.
    Chainon* pliste = NULL;
    FILE* f = open_csv(filepath);
    if (f == NULL) return NULL;
    Victim a;
    int resultat;
    while ((resultat = read_next_victim(f, &a)) == 1) {
        int age = victim_age(a);
        //Ne retenir que les victimes dont l'âge, le genre et le type sont valides.
        if (age >= 0 && (a.gender == 1 || a.gender == 2) && a.user_type >= 1 && a.user_type <= 3) {
            Chainon* ancien = rechercherAge(pliste, age);
            pliste = ajouterVictime(pliste, age, a.gender, a.user_type);
            //Vérifier que la création d'un nouvel âge a réussi.
            if (ancien == NULL && rechercherAge(pliste, age) == NULL) {
                printf("Erreur allocation memoire.\n");
                libererListe(pliste); fclose(f); return NULL;
            }
        }
    }
    if (resultat == -1 || ferror(f)) {
        printf("Statistiques incompletes !\n");
        libererListe(pliste); fclose(f); return NULL;
    }
    fclose(f);
    return pliste;
}

int maximumVictimesFiltrees(Chainon* pliste, int gender, int user_type){ //Recherche du plus grand effectif d'un filtre selon les âges.
    int maxVictimes = 0;
    Chainon* p1 = pliste;
    int victimes = 0;
    while(p1!=NULL){
         victimes = victimesFiltreesAge(p1,gender,user_type);
         if(victimes>maxVictimes){
           maxVictimes = victimes;
         }
         p1 = p1->suivant;
    }
    return maxVictimes;
}
        
