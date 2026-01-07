#include <stdio.h>
#include "queries.h"
#include "managers/passengersManager.h"
#include "utils/date.h"

struct queryresult4 {
    char* document_number;
    char* first_name;
    char* last_name;
    char* dob;
    char* nationality;
    int count_top_10;
};

typedef struct {
    char* document_number;
    int current_streak;
    int best_streak;
    int last_week; 
} PassengerCount;

#define MAX_PASSENGERS 10000 // <----


void formatQuery4(QueryResult4* q4, char* output, int size, char separator){
    if (!q4 || !output) return;
    
    snprintf(output, size, "%s%c%s %s%c%s%c%s%c%d\n",
                q4->document_number, separator,
                q4->first_name, q4->last_name, separator,
                q4->dob, separator,
                q4->nationality, separator,
                q4->count_top_10);
}

void updatePassengers(char* passenger_id[], int n, PassengerCount pc[], int* size) {
    for (int i = 0; i < *size; i++) {
        pc[i].last_week = 0;
    }

    for (int j = 0; j < n; j++) {
        if (passenger_id[j] == NULL) continue;
        int found = 0;
        for (int i = 0; i < *size; i++) {
            if (strcmp(pc[i].document_number, passenger_id[j]) == 0) {
                found = 1;
                if (pc[i].current_streak > 0)
                    pc[i].current_streak++;
                else
                    pc[i].current_streak = 1;

                if (pc[i].current_streak > pc[i].best_streak)
                    pc[i].best_streak = pc[i].current_streak;

                pc[i].last_week = 1;
                break;
            }
        }
        if (!found && *size < MAX_PASSENGERS) {
            pc[*size].document_number = strdup(passenger_id[j]);
            pc[*size].current_streak = 1;
            pc[*size].best_streak = 1;
            pc[*size].last_week = 1;
            (*size)++;
        }
    }

    for (int i = 0; i < *size; i++) {
        if (!pc[i].last_week) {
            pc[i].current_streak = 0;
        }
    }
}

void bestPassenger(PassengerCount* pc, int size, char** document_number, int* count){
    int best = 0;

    for (int i = 1; i < size; i++) {
        if (pc[i].best_streak > pc[best].best_streak ||
           (pc[i].best_streak == pc[best].best_streak &&
            strcmp(pc[i].document_number, pc[best].document_number) < 0)) {
            best = i;
        }
    }

    *document_number = pc[best].document_number;
    *count = pc[best].best_streak;
}

QueryResult4* buildQueryResult4(PassengersManager* passengers, char* document_number, int count) {
    QueryResult4* q4 = malloc(sizeof(QueryResult4));
    if (!q4 || !document_number) return NULL;

    q4->document_number = strdup(document_number);
    q4->first_name = getPassengerManagerFirstName(passengers, document_number);
    q4->last_name = getPassengerManagerLastName(passengers, document_number);
    q4->dob = getPassengerManagerDob(passengers, document_number);
    q4->nationality = getPassengerManagerNationality(passengers, document_number);
    q4->count_top_10 = count;
    
    return q4;
}

void freeQueryResult4(QueryResult4* q4) {
    if (!q4) return;
    
    free(q4->document_number);
    free(q4->first_name);
    free(q4->last_name);
    free(q4->dob);
    free(q4->nationality);
    free(q4);
}

void printTop10(char* top10[], int n) {
    printf("=== TOP 10 ===\n");
    for (int i = 0; i < n; i++) {
        if (top10[i] != NULL) {
            printf("%d. %s\n", i + 1, top10[i]);
        } else {
            printf("%d. (empty)\n", i + 1);
        }
    }
    printf("==============\n\n");
}

QueryResult4* query4(PassengersManager* passengers, char* begin_date, char* end_date) {
    // determinar semanas em questão
    // determinar utilizador que mais se repete consecutivamente

    PassengerCount pc[MAX_PASSENGERS]; // array (ineficiente?)
    int pc_size = 0;

    Date* current = get_sunday(parse_date(begin_date)); // tem de ver o caso em que não há datas!
    Date* last = get_sunday(parse_date(end_date)); // falta dar free das datas e dar return nos casos errados

    // Percorrer semanas
    while (date_compare(current, last) <= 0) {
        char* top10[10];
        getTop10(passengers, current, top10); // função do manager
        //printTop10(top10, 10);
        updatePassengers(top10, 10, pc, &pc_size);
        current = add_days(current, 7);
    }

    // Encontrar o melhor passageiro
    char* document_number; // ver se realmente guarda o dn
    int count;
    bestPassenger(pc, pc_size, &document_number, &count);

    // preencher q4
    QueryResult4* q4 = buildQueryResult4(passengers, document_number, count);

    free(current);
    free(last);
    return q4;
}
