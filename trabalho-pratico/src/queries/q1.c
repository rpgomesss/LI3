#include <stdio.h>
#include "queries.h"
#include "managers/airportsManager.h" 

struct queryresult1 {
  char *code;
  char *name;
  char *city;
  char *country;
  char *type;
  int arrivalCount;
  int departureCount;
};

void formatQuery1(QueryResult1* q1, char* output, int size, char separator){
    if (!q1 || !output || q1->code == NULL) return;
    snprintf(output, size, "%s%c%s%c%s%c%s%c%s%c%d%c%d",
                q1->code, separator,
                q1->name, separator,
                q1->city, separator,
                q1->country, separator,
                q1->type, separator,
                q1->arrivalCount, separator,
                q1->departureCount);
}

QueryResult1* createQueryResult1(void) {
    QueryResult1 *q1 = malloc(sizeof(QueryResult1));
    if (!q1) return NULL;

    q1->code = NULL;
    q1->name = NULL;
    q1->city = NULL;
    q1->country = NULL;
    q1->type = NULL;
    q1->arrivalCount = 0;
    q1->departureCount = 0;

    return q1; 
}

void freeQueryResult1(QueryResult1 *q1) {
    if (!q1) return;
    
    free(q1->code);
    free(q1->name);
    free(q1->city);
    free(q1->country);
    free(q1->type);
    free(q1);
}

QueryResult1* query1(char *code, AirportsManager *t) {
    QueryResult1 *q1 = createQueryResult1();
    if (!q1) return NULL;

    int ok = getAirportsManagerData(
        t,
        code,
        &q1->code,
        &q1->name,
        &q1->city,
        &q1->country,
        &q1->type,
        &q1->arrivalCount,
        &q1->departureCount
    );

    if (!ok) {
        freeQueryResult1(q1);
        return NULL;
    }

    return q1;
}