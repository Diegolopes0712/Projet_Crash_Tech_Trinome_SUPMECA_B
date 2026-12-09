#ifndef AGE_DATA_H
#define AGE_DATA_H

typedef struct AgeNode {
    int age;
    int maleDrivers, malePassengers, malePedestrians, femaleDrivers, femalePassengers, femalePedestrians;
    struct AgeNode* next;
} AgeNode;

AgeNode* createNode(int age);
AgeNode* findAge(AgeNode* head, int age);
void updateStatistics(AgeNode* p, int gender, int user_type);
AgeNode* addVictim(AgeNode* head, int age, int gender, int user_type);
void displayStatistics(AgeNode* head);
void freeList(AgeNode* head);
int totalVictims(AgeNode* p);
int totalMen(AgeNode* p);
int totalWomen(AgeNode* p);
int totalDrivers(AgeNode* p);
int totalPassengers(AgeNode* p);
int totalPedestrians(AgeNode* p);
float calculatePercentage(int count, int total);
int totalVictimsList(AgeNode* head);
int totalMenList(AgeNode* head);
int totalWomenList(AgeNode* head);
int totalDriversList(AgeNode* head);
int totalPassengersList(AgeNode* head);
int totalPedestriansList(AgeNode* head);
void displayAgePercentages(AgeNode* head);
void displayGenderPercentages(AgeNode* head);
void displayUserPercentages(AgeNode* head);
int mostRepresentedAge(AgeNode* head);
int leastRepresentedAge(AgeNode* head);
int minAge(AgeNode* head);
int maxAge(AgeNode* head);
int ageRange(AgeNode* head);
int distinctAgeCount(AgeNode* head);
float meanAge(AgeNode* head);
float medianAge(AgeNode* head);
float ageStandardDeviation(AgeNode* head);
void displayGlobalStatistics(AgeNode* head);
void displayAgeSummary(AgeNode* head);
int totalFilteredVictims(AgeNode* head, int gender, int user_type);
void displayFilteredPyramid(AgeNode* head, int gender, int user_type);
void displayAgePyramid(AgeNode* head);
void ageDataMenu(AgeNode* head);
AgeNode* loadAgeData(const char* filepath);
int maxFilteredVictims(AgeNode* head, int gender, int user_type);
int totalVictimsInAgeRange(AgeNode* head, int minAge, int maxAge, int gender, int user_type);
int maxVictimsInAgeRanges(AgeNode* head, int rangeSize, int gender, int user_type);
void displayAgeRangePyramid(AgeNode* head, int rangeSize, int gender, int user_type);

#endif


