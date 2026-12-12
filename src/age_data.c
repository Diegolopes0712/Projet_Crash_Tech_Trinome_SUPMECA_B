#include"age_data.h"
#include"csv_reader.h"
#include<stdio.h>
#include<stdlib.h>
#include<math.h> 
#include<string.h>

static int filteredVictimsAtAge(AgeNode* p, int gender, int user_type) { //Compter les victimes d'un âge selon les filtres.
    if (gender < 0 || gender > 2 || user_type < 0 || user_type > 3) {
       return 0;
    }
    int total = 0;
    if (gender == 0 || gender == 1) {
        if (user_type == 0 || user_type == 1) total += p->maleDrivers;
        if (user_type == 0 || user_type == 2) total += p->malePassengers;
        if (user_type == 0 || user_type == 3) total += p->malePedestrians;
    }
    if (gender == 0 || gender == 2) {
        if (user_type == 0 || user_type == 1) total += p->femaleDrivers;
        if (user_type == 0 || user_type == 2) total += p->femalePassengers;
        if (user_type == 0 || user_type == 3) total += p->femalePedestrians;
    }
    return total;
}

AgeNode* createNode(int age) {
    AgeNode* p = calloc(1, sizeof *p);
    if (p != NULL) p->age = age;
    return p;
}

AgeNode* findAge(AgeNode* head, int age) { //Rechercher un chainon correspondant à un âge donné.
    while (head != NULL && head->age != age) head = head->next;
    return head;
}

void updateStatistics(AgeNode* p, int gender, int user_type) { //Mettre à jour les statistiques d'un chainon.
    if (gender == 1) {
        if (user_type == 1) p->maleDrivers++;
        else if (user_type == 2) p->malePassengers++;
        else if (user_type == 3) p->malePedestrians++;
    } else if (gender == 2) {
        if (user_type == 1) p->femaleDrivers++;
        else if (user_type == 2) p->femalePassengers++;
        else if (user_type == 3) p->femalePedestrians++;
    }
}

AgeNode* addVictim(AgeNode* head, int age, int gender, int user_type) {
    AgeNode *previous = NULL, *current = head;
    //Rechercher la position d insertion dans la liste triée.
    while (current != NULL && current->age < age) {
        previous = current;
        current = current->next;
    }
    if (current != NULL && current->age == age) {
        updateStatistics(current, gender, user_type);
        return head;
    }
    //Creer un chainon uniquement si cet age est absent.
    AgeNode* newNode = createNode(age);
    if (newNode == NULL) return head;
    updateStatistics(newNode, gender, user_type);
    newNode->next = current;
    if (previous == NULL) return newNode;
    previous->next = newNode;
    return head;
}

void displayStatistics(AgeNode* head) {
    for (AgeNode* p = head; p != NULL; p = p->next)
        printf("%d ans : HC=%d HP=%d HPT=%d FC=%d FP=%d FPT=%d\n", p->age,p->maleDrivers,p->malePassengers,p->malePedestrians,p->femaleDrivers,p->femalePassengers,p->femalePedestrians);
}

void freeList(AgeNode* head) { //Libérer toute la liste.
    while (head != NULL) {
        AgeNode* next = head->next;
        free(head);
        head = next;
    }
}

int totalVictims(AgeNode* p) {
    return p->maleDrivers+p->malePassengers+p->malePedestrians+p->femaleDrivers+p->femalePassengers+p->femalePedestrians;
}

int totalMen(AgeNode* p) {
    return p->maleDrivers+p->malePassengers+p->malePedestrians;
}

int totalWomen(AgeNode* p) {
    return p->femaleDrivers+p->femalePassengers+p->femalePedestrians;
}

int totalDrivers(AgeNode* p) {
    return p->maleDrivers+p->femaleDrivers;
}

int totalPassengers(AgeNode* p) {
    return p->malePassengers+p->femalePassengers;
}

int totalPedestrians(AgeNode* p) {
    return p->malePedestrians+p->femalePedestrians;
}

float calculatePercentage(int count, int total) {
    if (total == 0) return 0.0f;
    return (float)count / total * 100;
}

int totalVictimsList(AgeNode* head) {
    int total = 0;
    for (AgeNode* p = head; p != NULL; p = p->next) total += totalVictims(p);
    return total;
}

int totalMenList(AgeNode* head) {
    int total = 0;
    for (AgeNode* p = head; p != NULL; p = p->next) total += totalMen(p);
    return total;
}

int totalWomenList(AgeNode* head) {
    int total = 0;
    for (AgeNode* p = head; p != NULL; p = p->next) total += totalWomen(p);
    return total;
}

int totalDriversList(AgeNode* head) {
    int total = 0;
    for (AgeNode* p = head; p != NULL; p = p->next) total += totalDrivers(p);
    return total;
}

int totalPassengersList(AgeNode* head) {
    int total = 0;
    for (AgeNode* p = head; p != NULL; p = p->next) total += totalPassengers(p);
    return total;
}

int totalPedestriansList(AgeNode* head) {
    int total = 0;
    for (AgeNode* p = head; p != NULL; p = p->next) total += totalPedestrians(p);
    return total;
}

void displayAgePercentages(AgeNode* head) {
    int total = totalVictimsList(head);
    for (AgeNode* p = head; p != NULL; p = p->next)
        printf("%d ans : %.2f %%\n", p->age, calculatePercentage(totalVictims(p), total));
}

void displayGenderPercentages(AgeNode* head) {
    for (AgeNode* p = head; p != NULL; p = p->next) {
        int total = totalVictims(p);
        printf("%d ans : ", p->age);
        printf("Hommes : %.2f %%  ", calculatePercentage(totalMen(p), total));
        printf("Femmes : %.2f %%  ", calculatePercentage(totalWomen(p), total));
        printf("\n");
    }
}

void displayUserPercentages(AgeNode* head) {
    for (AgeNode* p = head; p != NULL; p = p->next) {
        int total = totalVictims(p);
        printf("%d ans : ", p->age);
        printf("Conducteurs : %.2f %%  ", calculatePercentage(totalDrivers(p), total));
        printf("Passagers : %.2f %%  ", calculatePercentage(totalPassengers(p), total));
        printf("Pietons : %.2f %%  ", calculatePercentage(totalPedestrians(p), total));
        printf("\n");
    }
}

int mostRepresentedAge(AgeNode* head) {
    if (head == NULL) return -1;
    AgeNode* best = head;
    for (AgeNode* p = head->next; p != NULL; p = p->next)
        if (totalVictims(p) > totalVictims(best)) best = p;
    return best->age;
}

int leastRepresentedAge(AgeNode* head) {
    if (head == NULL) return -1;
    AgeNode* best = head;
    for (AgeNode* p = head->next; p != NULL; p = p->next)
        if (totalVictims(p) < totalVictims(best)) best = p;
    return best->age;
}

int minAge(AgeNode* head) {
    if(head == NULL){
      return -1;
    }
    else{
      return head->age;
    }
}

int maxAge(AgeNode* head) {
    if (head == NULL) return -1;
    while (head->next != NULL) head = head->next;
    return head->age;
}

int ageRange(AgeNode* head) { //Calcul de l'âge entre l'âge minimum et l'âge maximum.
    if (head == NULL) return -1;
    return maxAge(head) - minAge(head);
}

int distinctAgeCount(AgeNode* head) {
    int total = 0;
    for (AgeNode* p = head; p != NULL; p = p->next) total++;
    return total;
}

float meanAge(AgeNode* head) {
    long long sum = 0;
    int total = totalVictimsList(head);
    if (total == 0) return -1.0f;
    for (AgeNode* p = head; p != NULL; p = p->next) sum += (long long)p->age * totalVictims(p);
    return (float)sum / total;
}

float medianAge(AgeNode* head) {
    int total = totalVictimsList(head);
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
    int cumulative = 0, age1 = -1, age2 = -1;
    for (AgeNode* p = head; p != NULL; p = p->next) {
        cumulative += totalVictims(p);
        if (total % 2 == 1 && cumulative >= position) return p->age;
        if (total % 2 == 0 && age1 == -1 && cumulative >= position1) age1 = p->age;
        if (total % 2 == 0 && age2 == -1 && cumulative >= position2) {
            age2 = p->age;
            return (age1 + age2) / 2.0f;
        }
    }
    return -1.0f;
}

float ageStandardDeviation(AgeNode* head) {
    int total = totalVictimsList(head);
    if (total == 0) return -1.0f;
    float mean = meanAge(head), sum = 0.0f;
    for (AgeNode* p = head; p != NULL; p = p->next) {
        float deviation = mean - p->age;
        sum += deviation * deviation * totalVictims(p);
    }
    return sqrtf(sum / total);
}

void displayGlobalStatistics(AgeNode* head) {
    int total = totalVictimsList(head);
    printf("\n=== STATISTIQUES GLOBALES ===\nTotal : %d\n", total);
    int menCount = totalMenList(head);
    printf("Hommes : %d (%.2f %%)\n", menCount, calculatePercentage(menCount, total));
    int womenCount = totalWomenList(head);
    printf("Femmes : %d (%.2f %%)\n", womenCount, calculatePercentage(womenCount, total));
    int driverCount = totalDriversList(head);
    printf("Conducteurs : %d (%.2f %%)\n", driverCount, calculatePercentage(driverCount, total));
    int passengerCount = totalPassengersList(head);
    printf("Passagers : %d (%.2f %%)\n", passengerCount, calculatePercentage(passengerCount, total));
    int pedestrianCount = totalPedestriansList(head);
    printf("Pietons : %d (%.2f %%)\n", pedestrianCount, calculatePercentage(pedestrianCount, total));
}

void displayAgeSummary(AgeNode* head) {
    printf("\n=== BILAN DES AGES ===\n");
    printf("Total : %d\n", totalVictimsList(head));
    printf("Ages distincts : %d\n", distinctAgeCount(head));
    printf("Minimum : %d\n", minAge(head));
    printf("Maximum : %d\n", maxAge(head));
    printf("Amplitude : %d\n", ageRange(head));
    printf("Moyenne : %.2f\n", meanAge(head));
    printf("Mediane : %.2f\n", medianAge(head));
    printf("Ecart-type : %.2f\n", ageStandardDeviation(head));
    printf("Age le plus represente : %d\n", mostRepresentedAge(head));
    printf("Age le moins represente : %d\n", leastRepresentedAge(head));
}

int totalFilteredVictims(AgeNode* head, int gender, int user_type) {
    int total = 0;
    for (AgeNode* p = head; p != NULL; p = p->next) total += filteredVictimsAtAge(p, gender, user_type);
    return total;
}

void displayFilteredPyramid(AgeNode* head, int gender, int user_type) {
    int total = totalFilteredVictims(head, gender, user_type);
    if (total == 0) { printf("Aucune victime a analyser.\n"); return; }
    //L'âge le plus représenté fixe la longueur maximale de 50 caractères.
    float maxPercentage = calculatePercentage(maxFilteredVictims(head, gender, user_type), totalFilteredVictims(head, gender, user_type));
    float scale = (float)maxPercentage/50;
    printf("\n=== PYRAMIDE DES AGES (1 # = %.3f %%) ===\n",scale);
    for (AgeNode* p = head; p != NULL; p = p->next) {
        float victimPercentage = calculatePercentage(filteredVictimsAtAge(p, gender, user_type), total);
        int barCount = (victimPercentage/maxPercentage)*50;
        //Garder une barre visible pour tout effectif non nul.
        if(filteredVictimsAtAge(p,gender,user_type)>=1 && barCount==0){
          barCount = 1;
        }
        printf("%3d ans | ", p->age);
        for (int i = 0; i < barCount; i++) printf("#");
        printf(" %.2f %%\n", victimPercentage);
    }
}

void displayAgePyramid(AgeNode* head) {
    displayFilteredPyramid(head, 0, 0);
}

void ageDataMenu(AgeNode* head) {
    int choice, gender, user_type, rangeSize;
    do {
        printf("\n=== AGE_DATA ===\n1. Statistiques globales\n2. Bilan des ages\n3. Pyramide des ages\n4. Statistiques par genre\n5. Statistiques par usager\n6. Pyramide filtree\n7. Pyramide par tranches d'age\n0. Quitter\nChoix : ");
        if (scanf("%d", &choice) != 1) { printf("Mauvaise saisie !\n"); return; }
        switch (choice) {
            case 1: displayGlobalStatistics(head); break;
            case 2: displayAgeSummary(head); break;
            case 3: displayAgePyramid(head); break;
            case 4: displayGenderPercentages(head); break;
            case 5: displayUserPercentages(head); break;
            case 6:
                printf("Genre (0 Tous, 1 Hommes, 2 Femmes) : ");
                if (scanf("%d", &gender) != 1) { printf("Mauvaise saisie !\n"); return; }
                printf("Usager (0 Tous, 1 Conducteurs, 2 Passagers, 3 Pietons) : ");
                if (scanf("%d", &user_type) != 1) { printf("Mauvaise saisie !\n"); return; }
                if (gender < 0 || gender > 2 || user_type < 0 || user_type > 3) { printf("Filtres invalides.\n"); break; }
                displayFilteredPyramid(head, gender, user_type); break;
            case 7:
                printf("Largeur des tranches d'age (1 a 121 ans) : ");
                if(scanf("%d", &rangeSize) != 1){
                  printf("Mauvaise saisie !\n");
                  return;
                }
                if(rangeSize < 1 || rangeSize > 121){
                  printf("Largeur incorrecte !\n");
                  break;
                }
                printf("Genre (0 Tous, 1 Hommes, 2 Femmes) : ");
                if (scanf("%d", &gender) != 1) { printf("Mauvaise saisie !\n"); return; }
                printf("Usager (0 Tous, 1 Conducteurs, 2 Passagers, 3 Pietons) : ");
                if (scanf("%d", &user_type) != 1) { printf("Mauvaise saisie !\n"); return; }
                if (gender < 0 || gender > 2 || user_type < 0 || user_type > 3) { printf("Filtres invalides.\n"); break; }
                displayAgeRangePyramid(head,rangeSize,gender,user_type);
                break;
            case 0: printf("Fermeture du menu.\n"); break;
            default: printf("Choix invalide.\n"); break;
        }
    } while (choice != 0);
}

AgeNode* loadAgeData(const char* filepath) { //Lecture du fichier CSV et construction de la liste chainée.
    AgeNode* head = NULL;
    FILE* f = open_csv(filepath);
    if (f == NULL) return NULL;
    Victim a;
    int result;
    while ((result = read_next_victim(f, &a)) == 1) {
        int age = victim_age(a);
        //Ne retenir que les victimes dont l'âge, le genre et le type sont valides.
        if (age >= 0 && (a.gender == 1 || a.gender == 2) && a.user_type >= 1 && a.user_type <= 3) {
            AgeNode* existing = findAge(head, age);
            head = addVictim(head, age, a.gender, a.user_type);
            //Vérifier que la création d'un nouvel âge a réussi.
            if (existing == NULL && findAge(head, age) == NULL) {
                printf("Erreur allocation memoire.\n");
                freeList(head); fclose(f); return NULL;
            }
        }
    }
    if (result == -1 || ferror(f)) {
        printf("Statistiques incompletes !\n");
        freeList(head); fclose(f); return NULL;
    }
    fclose(f);
    return head;
}

int maxFilteredVictims(AgeNode* head, int gender, int user_type){ //Recherche du plus grand effectif d'un filtre selon les âges.
    int maxVictims = 0;
    AgeNode* p1 = head;
    int victims = 0;
    while(p1!=NULL){
         victims = filteredVictimsAtAge(p1,gender,user_type);
         if(victims>maxVictims){
           maxVictims = victims;
         }
         p1 = p1->next;
    }
    return maxVictims;
}
        
int totalVictimsInAgeRange(AgeNode* head, int minAge, int maxAge, int gender, int user_type){
    AgeNode* p = head;
    int total = 0;
    while(p!=NULL){
         if(p->age>=minAge && p->age<=maxAge){
           total += filteredVictimsAtAge(p,gender,user_type);
         }
         p=p->next;
    }
    return total;
}
    
int maxVictimsInAgeRanges(AgeNode* head, int rangeSize, int gender, int user_type){
    if(rangeSize<=0 || rangeSize>121){
      printf(" \n Largeur incorrecte ! \n ");
      return -1;
    }
    else if(head==NULL){
      printf(" \n Liste vide ! \n ");
      return -2;
    }
    else{
      int maxVictims = 0;
      int victims = 0;
      int min = 0;
      int max = rangeSize-1;
      int maximumAge = maxAge(head);
      while(min<=maximumAge){
           victims = totalVictimsInAgeRange(head,min,max,gender,user_type);
           if(victims>maxVictims){
             maxVictims = victims;
           }
           min += rangeSize;
           max += rangeSize;
      }
       return maxVictims;
    }
}

void displayAgeRangePyramid(AgeNode* head, int rangeSize, int gender, int user_type){
     if(rangeSize<=0 || rangeSize>121){
      printf(" \n Largeur incorrecte ! \n ");
      return;
     }
     else if(head==NULL){
      printf(" \n Liste vide ! \n ");
      return;
     }
     int total = totalFilteredVictims(head, gender, user_type);
     int maxVictims = maxVictimsInAgeRanges(head,rangeSize,gender,user_type);
     if(total==0 || maxVictims <= 0){
       printf("\n Aucune victime correspondante ! \n");
       return;
     }
     int min = 0;
     int max = rangeSize-1;
     int maximumAge = maxAge(head);
     while(min<=maximumAge){
          int victims = totalVictimsInAgeRange(head,min,max,gender,user_type);
          float percentage = calculatePercentage(victims,total);
          int nbHash = ((float)victims/maxVictims)*50;
          if(victims>=1 && nbHash==0){
            nbHash=1;
          }
          printf("%3d - %3d ans | ",min,max);
          for(int i=0;i<nbHash;i++){
             printf("#");
          }
          for(int j=0;j<(50-nbHash);j++){
             printf(" ");
          }
          printf(" | %6.2f %%\n",percentage);
          min += rangeSize;
          max += rangeSize;
     }
}
     
           
         
    
    
