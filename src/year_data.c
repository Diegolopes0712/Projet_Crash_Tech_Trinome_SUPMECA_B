#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
#include "csv_reader.h"

void init_years(YearData years[], int nb_years){             //initialisation du tableau de structures pour toutes les annees
    for(int i = 0; i < nb_years; i++){
        years[i].accidents = 0;
        years[i].unhurt = 0;
        years[i].killed = 0;
        years[i].serious = 0;
        years[i].light = 0;
        years[i].IDseen = NULL;
    }
}

static void free_id_tree(IdNode* root){                       //liberation recursive de l'AVL d'identifiants d'une annee
    if(root == NULL){
        return;
    }
    free_id_tree(root->left);
    free_id_tree(root->right);
    free(root);
}

void free_years(YearData years[], int nb_years){             //liberation de l'AVL d'identifiants de chaque annee
    for(int i = 0; i < nb_years; i++){
        free_id_tree(years[i].IDseen);
        years[i].IDseen = NULL;
    }
}

static IdNode* create_id_node(uint64_t collision_id){          //cree un nouveau noeud pour l'AVL des collision_id
    IdNode* new_node;

    new_node = malloc(sizeof(IdNode));
    if(new_node == NULL){
        return NULL;
    }
    new_node->collision_id = collision_id;
    new_node->bf = 0;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

static int id_height(IdNode* node){                            //calcule la hauteur d'un noeud
    if(node == NULL){
        return 0;
    }
    int lh = id_height(node->left);
    int rh = id_height(node->right);
    if(lh > rh){
        return 1 + lh;
    }
    else{
        return 1 + rh;
    }
}

static void id_update_bf(IdNode* node){                        //met a jour le facteur d'equilibre d'un noeud
    if(node != NULL){
        node->bf = id_height(node->left) - id_height(node->right);
    }
}

static IdNode* id_rotate_right(IdNode* y){                     //rotation a droite si desequilibre a gauche
    IdNode* x;
    IdNode* t;

    if(y == NULL || y->left == NULL){
        return y;
    }

    x = y->left;
    t = x->right;

    x->right = y;
    y->left = t;

    id_update_bf(y);
    id_update_bf(x);

    return x;
}

static IdNode* id_rotate_left(IdNode* x){                      //rotation a gauche si desequilibre a droite
    IdNode* y;
    IdNode* t;

    if(x == NULL || x->right == NULL){
        return x;
    }

    y = x->right;
    t = y->left;

    y->left = x;
    x->right = t;

    id_update_bf(x);
    id_update_bf(y);

    return y;
}

static IdNode* id_rotate_left_right(IdNode* node){             //double rotation : fils gauche penche a droite
    if(node == NULL || node->left == NULL){
        return node;
    }
    node->left = id_rotate_left(node->left);
    return id_rotate_right(node);
}

static IdNode* id_rotate_right_left(IdNode* node){             //double rotation : fils droit penche a gauche
    if(node == NULL || node->right == NULL){
        return node;
    }
    node->right = id_rotate_right(node->right);
    return id_rotate_left(node);
}

static IdNode* id_balance(IdNode* node){                       //reequilibre le noeud avec les rotations
    if(node == NULL){
        return NULL;
    }
    if(node->bf >= 2 && node->left != NULL){
        if(node->left->bf >= 0){
            return id_rotate_right(node);
        }
        else{
            return id_rotate_left_right(node);
        }
    }
    if(node->bf <= -2 && node->right != NULL){
        if(node->right->bf <= 0){
            return id_rotate_left(node);
        }
        else{
            return id_rotate_right_left(node);
        }
    }
    return node;
}

static IdNode* insert_id_avl(IdNode* node, uint64_t collision_id, int* h, int* is_new, int* error){    //insert noeud dans avl
    if(node == NULL){
        IdNode* new_node;

        new_node = create_id_node(collision_id);
        if(new_node == NULL){
            *error = 1;                                     //1 si malloc marche pas 
            *h = 0;
            return NULL;
        }
        *is_new = 1;                                              //1 si pas dans dans l'arbre, 0 si deja dedans
        *h = 1;
        return new_node;
    }

    if(collision_id < node->collision_id){
        node->left = insert_id_avl(node->left, collision_id, h, is_new, error);     //gauche : bf augmente
    }
    else if(collision_id > node->collision_id){
        node->right = insert_id_avl(node->right, collision_id, h, is_new, error);   //droite : bf diminue
        *h = -(*h);
    }
    else{
        *is_new = 0;                                                                //deja present
        *h = 0;
        return node;
    }

    if(*h != 0){
        node->bf = node->bf + *h;
        if(node->bf >= 2 || node->bf <= -2){
            node = id_balance(node);
            *h = 0;
        }
        else if(node->bf == 0){
            *h = 0;
        }
        else{
            *h = 1;
        }
    }

    return node;
}

int register_collision(YearData* year_data, uint64_t collision_id){      //compte l'accident seulement si il est nouveau
    int h = 0;
    int is_new = 0;
    int error = 0;

    year_data->IDseen = insert_id_avl(year_data->IDseen, collision_id, &h, &is_new, &error);
    if(error != 0){
        return -1;
    }

    if(is_new == 1){
        year_data->accidents++;
    }

    return 0;
}

void update_severity(YearData* year_data, int severity){            //mise a jour du compteur de gravite correspondant a la victime
    if(severity == UNHURT){
        year_data->unhurt++;
    }
    else if(severity == KILLED){
        year_data->killed++;
    }
    else if(severity == SERIOUS){
        year_data->serious++;
    }
    else if(severity == LIGHT){
        year_data->light++;
    }
}

void year_menu(YearData years[], int nb_years){
    int chosen_year;

    chosen_year = -1;
    while(chosen_year != 0){                                        //menu : annee entre 2005 et 2024, 1 pour le bonus, 0 pour quitter
        printf("\nEntrez une annee entre %d et %d (1 pour meilleure/pire annee, 0 pour quitter) : ", START_YEAR, END_YEAR);

        if(scanf("%d", &chosen_year) != 1){
            int c;

            while((c = getchar()) != '\n' && c != EOF){             //vide le reste de la ligne en cas de saisie invalide
            }
            if(c == EOF){
                chosen_year = 0;
            }
            else{
                printf("Saisie invalide.\n");
                chosen_year = -1;
            }
        }
        else if(chosen_year == 0){
            printf("Fin de la consultation \n");
        }
        else if(chosen_year == 1){
            bonus_year_data(years, nb_years);
        }
        else if(chosen_year < START_YEAR || chosen_year > END_YEAR){
            printf("Veuillez saisir une annee comprise entre %d et %d (1 pour le bonus, 0 pour quitter).\n", START_YEAR, END_YEAR);
        }
        else{
            int idx;

            idx = chosen_year - START_YEAR;
            if(idx >= 0 && idx < nb_years){
                printf("Annee %d -> accidents: %d , indemnes: %d , tues: %d , graves: %d , legers: %d\n", chosen_year, years[idx].accidents, years[idx].unhurt, years[idx].killed, years[idx].serious, years[idx].light);
            }
        }
    }
}

//Partie Bonus de year_data

int year_choice2_value(YearData a, int choice2){      //renvoie le parametre que l'on cherche en fonction du choix fait
    if(choice2 == 1){
        return a.accidents;
    }
    else if(choice2 == 2){
        return a.killed;
    }
    else if(choice2 == 3){
        return a.serious + a.light;
    }
    return 0;
}

void bonus_year_data(YearData years[], int nb_years){
    int best_idx;
    int worst_idx;
    int best_year;
    int worst_year;
    int best_val;
    int worst_val;
    int i;

    int choice = 0;
    int choice2 = 0;

    printf("\nMeilleure / Pire annee\n");
    printf("( 1 = meilleur, 2 = pire, 3 = les deux ) :\n");

    while(choice < 1 || choice > 3){                                //tant qu'une valeur valide n'est pas rentree on n'arrete pas
        printf("Votre choix ( 1 a 3 ) : ");

        if(scanf("%d", &choice) != 1){
            int c;
            while((c = getchar()) != '\n' && c != EOF){
            }
            if(c == EOF){
                return;
            }
            printf("Saisie invalide.\n");
            choice = 0;
        }
        else if(choice < 1 || choice > 3){
            printf("Choix invalide.\n");
        }
    }

    printf("Critere : 1 = accidents, 2 = morts, 3 = blesses\n");

    while(choice2 < 1 || choice2 > 3){                              //tant qu'une valeur valide n'est pas rentree on n'arrete pas
        printf("Votre choix ( 1 a 3 ) : ");
        if(scanf("%d", &choice2) != 1){
            int c;

            while((c = getchar()) != '\n' && c != EOF){
            }
            if(c == EOF){
                return;
            }
            printf("Saisie invalide.\n");
            choice2 = 0;
        }
        else if(choice2 < 1 || choice2 > 3){
            printf("Critere invalide.\n");
        }
    }

    best_idx = 0;
    worst_idx = 0;
    best_year = 0;
    worst_year = 0;
    best_val = year_choice2_value(years[0], choice2);           //initialise min et max avec la premiere annee
    worst_val = best_val;

    for(i = 1; i < nb_years; i++){                              //parcourt toutes les annees pour trouver min et max
        int val;

        val = year_choice2_value(years[i], choice2);
        if(val < best_val){
            best_val = val;
            best_idx = i;
        }
        if(val > worst_val){
            worst_val = val;
            worst_idx = i;
        }
    }

    best_year = START_YEAR + best_idx;                          //convertit l'indice en annee reelle
    worst_year = START_YEAR + worst_idx;

    if(choice == 1 || choice == 3){
        printf("Meilleure annee : %d avec %d \n", best_year, best_val);
    }
    if(choice == 2 || choice == 3){
        printf("Pire annee : %d avec %d \n", worst_year, worst_val);
    }
}

int year_data(FILE* file){       //lit le fichier cumule les statistiques par annee puis lance le menu
    YearData years[NB_YEARS];
    Victim a;
    int read_status;

    if(file == NULL){
        return 1;
    }

    init_years(years, NB_YEARS);

    while((read_status = read_next_victim(file, &a)) == 1){         //lit victime du fichier CSV tant qu'il n'y a pas d'erreur
        if(a.year >= START_YEAR && a.year <= END_YEAR){
            int index;

            index = a.year - START_YEAR;

            if(register_collision(&years[index], a.collision_id) != 0){
                printf("Erreur allocation memoire.\n");
                free_years(years, NB_YEARS);
                return 1;
            }

            update_severity(&years[index], a.severity);
        }
    }

    if(read_status == -1){                                          //erreur de lecture du fichier CSV
        free_years(years, NB_YEARS);
        return 1;
    }

    year_menu(years, NB_YEARS);                                     //permet de consulter une annee, le bonus (1) ou quitter (0)
    free_years(years, NB_YEARS);

    return 0;
}
