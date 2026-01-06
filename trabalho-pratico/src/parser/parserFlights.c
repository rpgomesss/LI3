#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <glib.h>
#include "parser.h"
#include "managers/flightsManager.h"
#include "utils/datetime.h"
#include "utils/status.h"

int splitCSV(char *line, char *fields[], int maxFields){
    int count = 0;
    char *p = line;
    char *start = line;
    int in_quotes = 0;
    while (*p && count < maxFields) {
        if (*p == '"') in_quotes ^= 1;
        else if (*p == ',' && !in_quotes) {
            *p = '\0';
            if (*start == '"') start++;
            char *end = p - 1;
            if (*end == '"') *end = '\0';
            fields[count++] = start;
            start = p + 1;
        }
        p++;
    }
    if (count < maxFields) {
        if (*start == '"') start++;
        char *end = p - 1;
        if (*end == '"') *end = '\0';
        fields[count++] = start;
    }
    return count;
}

void parserFlight(FlightsManager *table, char *line, GHashTable *ht, AircraftsManager *arnvs){
    line[strcspn(line, "\r\n")] = 0;
    char *linhaOriginal = strdup(line);

    char *fields[12];
    int count = splitCSV(line, fields, 12);

    if (count != 12) {
        printf("Linha mal formatada: %s (tem %d campos)\n", fields[0] ? fields[0] : "(sem id)", count);
        return;
    }

    char *id = fields[0];
    char *departure_str = fields[1];
    char *actual_departure_str = fields[2];
    char *arrival_str = fields[3];
    char *actual_arrival_str = fields[4];
    int gate = atoi(fields[5]);
    Status* status = parseStatus(fields[6]);
    char *origin = fields[7];
    char *destination = fields[8];
    char *aircraft = fields[9];
    char *airline = fields[10];
    char *tracking_url = fields[11];

    Datetime* actual_departure = parseDatetime(actual_departure_str);
    Datetime* departure = parseDatetime(departure_str);
    Datetime* arrival = parseDatetime(arrival_str);
    
    if(verifyFlights(id, departure_str, actual_departure_str, fields[3], 
            actual_arrival_str, origin, destination, fields[6], aircraft, arnvs)){
        newFlight(table, id, actual_departure, departure, arrival, origin, destination, aircraft, 
                airline, tracking_url, status, gate);
        //if(!isCancelled(status)) incrementAircraftCount(ht, aircraft);
    }
    else addErrorsFile("flights_errors.csv",linhaOriginal);

    free(linhaOriginal);
}

void lerCSVFlights(FlightsManager *t, char* ficheiro, AircraftsManager *arnvs){
    FILE *f = fopen(ficheiro, "r");
    if (!f) {
        printf("Erro ao abrir ficheiro\n");
        return;
    }

    GHashTable *ht = g_hash_table_new(g_str_hash, g_str_equal);
    char *linha = NULL;
    size_t len = 0;
    getline(&linha, &len, f);
    while (getline(&linha, &len, f) != -1) {
        linha[strcspn(linha, "\n")] = '\0'; 
        parserFlight(t,linha, ht, arnvs);
    }

    //fillAircraftCounts(t, ht); // erro
    //freeAircraftCountHash(ht); // erro
    free(linha);
}
