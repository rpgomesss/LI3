#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <glib.h>
#include "parser.h"

typedef struct datetime {
    int year;
    int month;
    int day;
    int hour;
    int minute;
} Datetime;

typedef enum status {
    ON_TIME,
    DELAYED,
    CANCELLED
} Status;

int valida (){
    return 0;
}

Datetime parseDatetime(const char *str) {
    Datetime dt;
    sscanf(str, "%d-%d-%d %d:%d",
           &dt.year, &dt.month, &dt.day,
           &dt.hour, &dt.minute);
    return dt;
}

Status parseStatus(const char *str) {
    if (strcmp(str, "On Time") == 0) return ON_TIME;
    if (strcmp(str, "Delayed") == 0) return DELAYED;
    if (strcmp(str, "Cancelled") == 0) return CANCELLED;
    return ON_TIME;
}

int aircraftCompare(const void *a, const void *b) {
    const char *s1 = *(const char **)a;
    const char *s2 = *(const char **)b;

    int cmp = strncmp(s1, s2, 2);
    if (cmp != 0) return cmp;

    int num1 = atoi(s1 + 3); 
    int num2 = atoi(s2 + 3);

    return num1 - num2;
}

void sortAircraftList(char **list, size_t n) {
    qsort(list, n, sizeof(char*), aircraftCompare);
}

int splitCSV(char *line, char *fields[], int maxFields) {
    int i = 0;
    char *ptr = line;
    int inQuotes = 0;
    char *start = ptr;

    while (*ptr && i < maxFields) {
        if (*ptr == '"') {
            inQuotes = !inQuotes; 
        } else if (*ptr == ',' && !inQuotes) {
            *ptr = '\0';
            fields[i++] = start;
            start = ptr + 1;
        }
        ptr++;
    }

    if (i < maxFields) {
        fields[i++] = start;
    }

    for (int j = 0; j < i; j++) {
        char *s = fields[j];
        if (s[0] == '"') s++;
        size_t len = strlen(s);
        if (len > 0 && s[len - 1] == '"') s[len - 1] = '\0';
        fields[j] = s;
    }

    return i;
}

void parserFlight(FlightTable *table, char *line) {
    line[strcspn(line, "\r\n")] = 0;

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
    Status status = parseStatus(fields[6]);
    char *origin = fields[7];
    char *destination = fields[8];
    char *aircraft = fields[9];
    char *airline = fields[10];
    char *tracking_url = fields[11];

    Datetime departure = parseDatetime(departure_str);
    Datetime arrival = parseDatetime(arrival_str);

    newFlight(table, id, departure, arrival, origin, destination,
              aircraft, airline, tracking_url, status, gate);
}

void lerCSV_Flights(FlightTable *t, char* ficheiro) {
    FILE *f = fopen(ficheiro, "r");
    if (!f) {
        printf("Erro ao abrir ficheiro\n");
        return;
    }

    char *linha = NULL;
    size_t len = 0;
    getline(&linha, &len, f);
    while (getline(&linha, &len, f) != -1) {
        linha[strcspn(linha, "\n")] = '\0'; 
        parserFlight(t,linha);
    }

    free(linha);
}
