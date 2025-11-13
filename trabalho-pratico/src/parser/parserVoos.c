#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <glib.h>
#include "parser.h"
#include "gestores/gestorVoos.h"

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

typedef struct AircraftCount {
    char *aircraft;
    int count;
} AircraftCount;

typedef struct {
    Datetime date;    
    Flight **flights;  
    size_t count;     
    size_t capacity;   
} DateRow;

typedef struct flightTable {
    DateRow *rows;     
    size_t count;     
    size_t capacity; 
    AircraftCount *aircrafts; 
    size_t aircraft_count;
    GHashTable *flightIndex;
} FlightTable;

// Atualiza a hash table com a contagem de aeronaves
void incrementAircraftCount(GHashTable *ht, const char *aircraft) {
    if (!ht || !aircraft) return;

    gpointer value = g_hash_table_lookup(ht, aircraft);
    if (!value) {
        int *count = malloc(sizeof(int));
        *count = 1;
        g_hash_table_insert(ht, strdup(aircraft), count);
    } else {
        int *count = (int*)value;
        (*count)++;
    }
}

// Converte hash table em AircraftCount array e ordena
int cmpAircraftCount(const void *a, const void *b) {
    const AircraftCount *aa = (const AircraftCount *)a;
    const AircraftCount *bb = (const AircraftCount *)b;

    if (aa->count != bb->count)
        return bb->count - aa->count; 

    return strcmp(aa->aircraft, bb->aircraft); 
}

void fillAircraftCounts(FlightTable *table, GHashTable *ht) {
    if (!table || !ht) return;

    size_t n = g_hash_table_size(ht);
    AircraftCount *arr = malloc(n * sizeof(AircraftCount));
    if (!arr) return;

    GHashTableIter iter;
    gpointer key, value;
    size_t i = 0;
    g_hash_table_iter_init(&iter, ht);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        arr[i].aircraft = strdup((char*)key);
        arr[i].count = *(int*)value;
        i++;
    }

    qsort(arr, n, sizeof(AircraftCount), cmpAircraftCount);

    if (table->aircrafts) {
        for (size_t j = 0; j < table->aircraft_count; j++)
            free(table->aircrafts[j].aircraft);
        free(table->aircrafts);
    }

    table->aircrafts = arr;
    table->aircraft_count = n;
}

// Função auxiliar para dar free da hash table temporária
void freeAircraftCountHash(GHashTable *ht) {
    if (!ht) return;
    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, ht);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        free(key);
        free(value);
    }
    g_hash_table_destroy(ht);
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

void parserFlight(FlightTable *table, char *line, GHashTable *ht, GHashTable *arnvs) {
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
    Status status = parseStatus(fields[6]);
    char *origin = fields[7];
    char *destination = fields[8];
    char *aircraft = fields[9];
    char *airline = fields[10];
    char *tracking_url = fields[11];

    Datetime actual_departure = parseDatetime(actual_departure_str);
    Datetime arrival = parseDatetime(arrival_str);
    
    if(verificaVoos(id, departure_str, actual_departure_str, fields[3], actual_arrival_str, origin, destination, fields[6], aircraft, arnvs)){
        newFlight(table, id, actual_departure, arrival, origin, destination, aircraft, airline, tracking_url, status, gate);
        if( status != CANCELLED ) incrementAircraftCount(ht, aircraft);
    }
    else addErrorsFile("flights_errors.csv",linhaOriginal);

    free(linhaOriginal);
}

void lerCSV_Flights(FlightTable *t, char* ficheiro, GHashTable *arnvs) {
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

    fillAircraftCounts(t, ht);
    freeAircraftCountHash(ht);
    free(linha);
}
