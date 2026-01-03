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

QueryResult6 *query6(PassengersManager *p, char *nationality){
    QueryResult6 *q = malloc(sizeof(QueryResult6));

    char **codes = NULL;
    int *counts = NULL;
    int n = 0;
    mostCommonAirport(p, nationality, &codes, &counts, &n);

    int i, max = 0;

    for(i=1; i<n; i++){
        if(counts[i] > counts[max] || (counts[i] == counts[max] && strcmp(codes[i], codes[max]) < 0))
            max = i;
    }

    q->code = strdup(codes[max]);
    q->passengerCount = counts[max];

    for (i = 0; i < n; i++)
        free(codes[i]);
    free(codes);
    free(counts);

    return q;
}