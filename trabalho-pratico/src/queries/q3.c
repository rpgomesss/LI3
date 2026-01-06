#include <stdio.h>
#include "queries.h"
#include "managers/flightsManager.h"
#include "managers/airportsManager.h"
#include "utils/date.h"

struct queryresult3 {
    char *code;
    char *name;
    char *city;
    char *country;
    int departure_count;
};

/* typedef struct { 
    char code[4]; 
    int count;
} AirportCount;

#define MAX_AIRPORTS 10000 // <---- */


void formatQuery3(QueryResult3* q3, char* output, int size, char separator){
    if (!q3 || !output) return;
    
    snprintf(output, size, "%s%c%s%c%s%c%s%c%d\n",
                q3->code, separator,
                q3->name, separator,
                q3->city, separator,
                q3->country, separator,
                q3->departure_count);
}


void freeQueryResult3(QueryResult3* q3) {
    if (!q3) return;
    free(q3->code);
    free(q3->name);
    free(q3->city);
    free(q3->country);
    free(q3);
}

QueryResult3* buildQuery3(char* code, char* name, char* city, char* country, int departure_count) {
    QueryResult3* q = (QueryResult3*)malloc(sizeof(QueryResult3));
    if (!q) return NULL;

    q->code = code ? strdup(code) : strdup("");
    q->name = name ? strdup(name) : strdup("");
    q->city = city ? strdup(city) : strdup("");
    q->country = country ? strdup(country) : strdup("");
    q->departure_count = departure_count;

    if (!q->code || !q->name || !q->city || !q->country) { freeQueryResult3(q); return NULL; }
    return q;
}


/*
void addDepartures(AirportCount* ac, char** codes, int* counts, int size, int *len){
    for (int i = 0; i < size; i++) {
        int found = 0;

        for (int j = 0; j < *len; j++) { // ineficiente
            if (strcmp(ac[j].code, codes[i]) == 0) {
                ac[j].count += counts[i];
                found = 1;
                break;
            }
        }

        if (!found && *len < MAX_AIRPORTS ) {
            strcpy(ac[*len].code, codes[i]);
            ac[*len].count = counts[i];
            (*len)++;
        }
    }
}

void findmostCommon(AirportCount* ac, int *len, char* code, int *count){
    if (*len == 0) { *count = 0; code[0] = '\0'; return; }

    int best = 0;
    for (int i = 1; i < *len; i++) {
        if (ac[i].count > ac[best].count ||
           (ac[i].count == ac[best].count &&
            strcmp(ac[i].code, ac[best].code) < 0)) {
            best = i;
        }
    }

    strcpy(code, ac[best].code);
    *count = ac[best].count;
}

QueryResult3* query3(AirportManager* airports, FlightManager* flights, char* begin_date, char* end_date){
    // contar as partidas por aeroporto, em cada dia
    // determinar o mais comum
    // sacar dados do aeroporto e preencher queryresult3

    Date* current = parse_date(begin_date);
    Date* end = parse_date(end_date);
    AirportCount* ac = malloc(MAX_AIRPORTS * sizeof(AirportCount)); // array
    int len = 0;
    while (date_compare(current, end) <= 0) {
        char** codes = NULL; // alocar memória ?
        int* counts = NULL;
        int size = 0;
        getFlightsOrigin(flights, current, codes, counts, &size); 
        addDepartures(ac, codes, counts, size, &len);
        current = add_days(current, 1);
    }

    char* code = malloc(4*sizeof(char)); // é preciso alocar?
    int count;
    findMostCommon(ac, &len, code, &count);

    char* name = getAirportName(airports, code);
    char* city = getAirportCity(airports, code);
    char* country = getAiportCountry(airports, code);
    QueryResult3* q3 = buildQuery3(code, name, city, country, count);

    free(ac);
    free(current);
    free(end);
    return q3;
} */

QueryResult3* query3(AirportsManager* airports, FlightsManager* flights, char* begin_date, char* end_date) {
    if (!flights || !airports || !begin_date || !end_date) return buildQuery3(NULL, NULL, NULL, NULL, 0);

    char best_code[4] = {0};
    int departure_count = 0;

    // pede ao FlightManager que determine o aeroporto com mais partidas
    int found = getTopAirportByDepartures(flights, begin_date, end_date, best_code, &departure_count);
    if (!found) return buildQuery3(NULL, NULL, NULL, NULL, 0);

    // obter dados do aeroporto
    char* name = getAirportName(airports, best_code);     // podem ser NULL
    char* city = getAirportCity(airports, best_code);
    char* country = getAirportCountry(airports, best_code);

    // buildQuery3 duplica as strings internamente (strdup), por isso é seguro passar ponteiros
    QueryResult3* q3 = buildQuery3(best_code, (char*)name, (char*)city, (char*)country, departure_count);

    return q3;
}