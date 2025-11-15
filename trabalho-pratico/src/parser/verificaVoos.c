#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "parser.h"
#include "gestores/gestorAeronaves.h"

int validaData(const char *data) {
    if (!data || strlen(data) < 10) return 0;

    int ano, mes, dia, hora = 0, min = 0;
    if (sscanf(data, "%d-%d-%d %d:%d", &ano, &mes, &dia, &hora, &min) < 3) return 0;
    if (ano < 1900 || mes < 1 || mes > 12 || dia < 1 || dia > 31) return 0;
    if (hora < 0 || hora > 23 || min < 0 || min > 59) return 0;
    if (ano > 2025) return 0;
    if (ano == 2025 && mes > 9) return 0;
    if (ano == 2025 && mes == 9 && dia > 30) return 0;

    return 1;
}

int dataAnterior(const char *d1, const char *d2) {
    int ano1, mes1, dia1, hora1 = 0, min1 = 0;
    int ano2, mes2, dia2, hora2 = 0, min2 = 0;
    
    if (sscanf(d1, "%d-%d-%d %d:%d", &ano1, &mes1, &dia1, &hora1, &min1) < 3) return 0;
    if (sscanf(d2, "%d-%d-%d %d:%d", &ano2, &mes2, &dia2, &hora2, &min2) < 3) return 0;

    if (ano1 != ano2) return ano1 < ano2;
    if (mes1 != mes2) return mes1 < mes2;
    if (dia1 != dia2) return dia1 < dia2;
    if (hora1 != hora2) return hora1 < hora2;
    return min1 < min2;
}

int verificaFlightId(const char *id) {
    if (strlen(id) != 7) return 0;
    if (!isupper(id[0]) || !isupper(id[1])) return 0;
    for (int i = 2; i < 7; i++)
        if (!isdigit(id[i])) return 0;
    return 1;
}

int verificaCodigoIATA(const char *codigo) {
    if (strlen(codigo) != 3) return 0;
    for (int i = 0; i < 3; i++)
        if (!isupper(codigo[i])) return 0;
    return 1;
}

int verificaVoos(char *id, char *departure, char *actualDeparture,
                 char *arrival, char *actualArrival, char *origin,
                 char *destination, char *status, char *aircraft, GHashTable *arnvs) {
    
    if (!verificaFlightId(id)) return 0;
    if (!verificaCodigoIATA(origin) || !verificaCodigoIATA(destination)) return 0;
    if (!existeAeronave(arnvs, aircraft)) return 0;
    
    if (!validaData(departure) || !validaData(arrival)) return 0;
    
    int actualDep_isNA = (strcmp(actualDeparture, "N/A") == 0);
    int actualArr_isNA = (strcmp(actualArrival, "N/A") == 0);
    
    if (!actualDep_isNA && !validaData(actualDeparture)) return 0;
    if (!actualArr_isNA && !validaData(actualArrival)) return 0;
    
    char status_char = status[0];
    int is_cancelled = (status_char == 'C' && strcmp(status, "Cancelled") == 0);
    int is_delayed = (status_char == 'D' && strcmp(status, "Delayed") == 0);
    int is_ontime = (status_char == 'O' && strcmp(status, "On Time") == 0);
    
    if (!is_cancelled && !is_delayed && !is_ontime) return 0;


    if (origin[0] == destination[0] && origin[1] == destination[1] && 
        origin[2] == destination[2]) return 0;

    if (dataAnterior(arrival, departure)) return 0;

    if (is_cancelled) {
        if (!actualDep_isNA || !actualArr_isNA) return 0;
    } 
    else if (is_delayed) {
        if (actualDep_isNA || actualArr_isNA) return 0;
        
        if (dataAnterior(actualDeparture, departure)) return 0;
        if (dataAnterior(actualArrival, arrival)) return 0;
        
        int depIgual = (strcmp(actualDeparture, departure) == 0);
        int arrIgual = (strcmp(actualArrival, arrival) == 0);
        
        if (depIgual && arrIgual) return 0;
    } 
    else {  
        if (actualDep_isNA || actualArr_isNA) return 0;
    
        if (dataAnterior(actualDeparture, departure)) return 0;
        if (dataAnterior(actualArrival, arrival)) return 0;
    }

    return 1;
}