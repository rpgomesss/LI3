#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <glib.h>
#include "parser.h"

#define MAX_ERROR_FILES 5

char *errorFilesNames[MAX_ERROR_FILES] = {
    "flights_errors.csv",
    "passengers_errors.csv",
    "airports_errors.csv",
    "aircrafts_errors.csv",
    "reservations_errors.csv"
};

FILE *error_files[MAX_ERROR_FILES] = {0};

FILE* getErrorFile(const char *name) {
    for (int i = 0; i < MAX_ERROR_FILES; i++) {
        if (strcmp(name, errorFilesNames[i]) == 0) {
            if (!error_files[i]) {
                char path[256];
                snprintf(path, sizeof(path), "resultados/%s", name);
                error_files[i] = fopen(path, "a");
                if (!error_files[i]) {
                    fprintf(stderr, "Erro ao abrir ficheiro %s\n", path);
                    return NULL;
                }
            }
            return error_files[i];
        }
    }
    return NULL;
}

void addErrorsFile(char *name, char *line) {
    FILE *f = getErrorFile(name);
    if (!f) return;
    fprintf(f, "%s\n", line);
}

void closeAllErrorFiles() {
    for (int i = 0; i < MAX_ERROR_FILES; i++) {
        if (error_files[i]) {
            fclose(error_files[i]);
            error_files[i] = NULL;
        }
    }
}

void parser(char *dataset_path, FlightTable* flights, AirportsManager* airports,
            GHashTable* aircrafts, GHashTable *passengers) {

    DIR *dir;
    struct dirent *entry;
    char reservations_path[100] = "";

    if ((dir = opendir(dataset_path)) == NULL) {
        perror("Erro ao abrir diretoria do dataset");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (!strcmp(entry->d_name, ".") || !strcmp(entry->d_name, ".."))
            continue;

        if (!strstr(entry->d_name, ".csv"))
            continue;

        char full_path[512];
        snprintf(full_path, sizeof(full_path), "%s/%s", dataset_path, entry->d_name);

        if (strcmp(entry->d_name, "flights.csv") == 0)
            lerCSVFlights(flights, full_path, aircrafts);
        else if (strcmp(entry->d_name, "passengers.csv") == 0)
            lerCSVPassengers(full_path, passengers);
        else if (strcmp(entry->d_name, "airports.csv") == 0)
            lerCSVAirports(airports, full_path);
        else if (strcmp(entry->d_name, "aircrafts.csv") == 0)
            lerCSVAircrafts(aircrafts, full_path);
        else if (strcmp(entry->d_name, "reservations.csv") == 0)
            strcpy(reservations_path, full_path);
        else
            printf("Aviso: ficheiro %s não reconhecido, ignorado.\n", entry->d_name);
    }

    if (strlen(reservations_path) > 0)
        lerCSVReservations(reservations_path, passengers, flights);
    else
        fprintf(stderr, "Aviso: reservations.csv não encontrado no dataset.\n");

    closedir(dir);
}
