#include <glib.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "queries.h"
#include "managers/passengersManager.h"
#include "managers/airportsManager.h"

typedef struct queryresult6{
    char *code;
    int passengerCount;
} QueryResult6;

/* char *getQ6Code(const Q6 *q) {
    return(strdup(q->code));
}

int getQ6PassengerCount(const Q6 *q) {
    return(q->passengerCount);
} */

void formatQuery6(QueryResult6 *q6, char *output, int size, char separator) {
    if (!q6 || q6->code == NULL) return;
    snprintf(output, size, "%s%c%d",
        q6->code,separator,
        q6->passengerCount
    );
}

QueryResult6* createQueryResult6(void) {
    QueryResult6 *q6 = malloc(sizeof(QueryResult6));
    q6->code = NULL;
    return q6;
}

void freeQueryResult6(QueryResult6 *q6) {
    if (!q6) return;

    free(q6->code);
    free(q6);
}

QueryResult6 *query6(PassengersManager *p, char *nationality){
    QueryResult6 *q = createQueryResult6();

    char **codes = NULL;
    int *counts = NULL;
    int n = 0;
    mostCommonAirport(p, nationality, &codes, &counts, &n);

    if (n == 0) {
        q->code = NULL;
        q->passengerCount = 0;
        return q;
    }

    int i, max = -1;
    for(int i = 0; i < n; i++){
        if(max == -1 || counts[i] > counts[max] || 
        (counts[i] == counts[max] && strcmp(codes[i], codes[max]) < 0)) {
            max = i;
        }
    }


    q->code = strdup(codes[max]);
    q->passengerCount = counts[max];

    for (i = 0; i < n; i++)
        free(codes[i]);
    free(codes);
    free(counts);

    return q;
}