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

void formatQuery3(QueryResult3* q3, char* output, int size, char separator){
    if (!q3 || !output || strcmp(q3->code, "") == 0) return;
    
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

QueryResult3* query3(AirportsManager* airports, FlightsManager* flights, char* begin_date, char* end_date) {
    if (!flights || !airports || !begin_date || !end_date) return buildQuery3(NULL, NULL, NULL, NULL, 0);

    char best_code[4] = {0};
    int departure_count = 0;

    int found = getTopAirportByDepartures(flights, begin_date, end_date, best_code, &departure_count);
    if (!found) return buildQuery3(NULL, NULL, NULL, NULL, 0); 

    char* name = getAirportName(airports, best_code);   
    char* city = getAirportCity(airports, best_code);
    char* country = getAirportCountry(airports, best_code);

    QueryResult3* q3 = buildQuery3(best_code, (char*)name, (char*)city, (char*)country, departure_count);

    return q3;
}