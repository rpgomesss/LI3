#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "parser.h"
#include "managers/aircraftsManager.h"
#include "utils/datetime.h"

int verifyFlightId(const char *id) {
    if (strlen(id) != 8 && strlen(id) != 7) return 0;
    if (!isupper(id[0]) || !isupper(id[1])) return 0;
    for (int i = 2; i < 7; i++)
        if (!isdigit(id[i])) return 0;
    return 1;
}

int verifyCodeIATA(const char *codigo) {
    if (strlen(codigo) != 3) return 0;
    for (int i = 0; i < 3; i++)
        if (!isupper(codigo[i])) return 0;
    return 1;
}

int verifyFlights(char *id, char *departure, char *actualDeparture,
                 char *arrival, char *actualArrival, char *origin,
                 char *destination, char *status, char *aircraft, AircraftsManager* aircrafts) {
    
    if (!verifyFlightId(id)) return 0;
    if (!verifyCodeIATA(origin) || !verifyCodeIATA(destination)) return 0;
    if (!existsAircraft(aircrafts, aircraft)) return 0; // falta
    if (!verifyDate(departure) || !verifyDate(arrival)) return 0;
    
    int actualDep_isNA = (strcmp(actualDeparture, "N/A") == 0);
    int actualArr_isNA = (strcmp(actualArrival, "N/A") == 0);
    
    if (!actualDep_isNA && !verifyDate(actualDeparture)) return 0;
    if (!actualArr_isNA && !verifyDate(actualArrival)) return 0;
    
    char status_char = status[0];
    int is_cancelled = (status_char == 'C' && strcmp(status, "Cancelled") == 0);
    int is_delayed = (status_char == 'D' && strcmp(status, "Delayed") == 0);
    int is_ontime = (status_char == 'O' && strcmp(status, "On Time") == 0);
    
    if (!is_cancelled && !is_delayed && !is_ontime) return 0;
    if (origin[0] == destination[0] && origin[1] == destination[1] && 
        origin[2] == destination[2]) return 0;
    if (previousDate(arrival, departure)) return 0;
    if (is_cancelled) {
        if (!actualDep_isNA || !actualArr_isNA) return 0;
    } 
    else if (is_delayed) {
        if (actualDep_isNA || actualArr_isNA) return 0;
        if (previousDate(actualDeparture, departure)) return 0;
        if (previousDate(actualArrival, arrival)) return 0;
        
        int depIgual = (strcmp(actualDeparture, departure) == 0);
        int arrIgual = (strcmp(actualArrival, arrival) == 0);
        if (depIgual && arrIgual) return 0;
    } 
    else {  
        if (actualDep_isNA || actualArr_isNA) return 0;
        if (previousDate(actualDeparture, departure)) return 0;
        if (previousDate(actualArrival, arrival)) return 0;
    }

    return 1;
}