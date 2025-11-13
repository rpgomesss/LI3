#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include  <glib.h>
#include "parser.h"

void addErrorsFile(char* name, char* line) {
    char path[100];
    sprintf(path, "resultados/%s", name);

    FILE *file = fopen(path, "a");
    if (!file) {
        printf("Erro ao abrir ficheiro %s", name);
        return;
    }

    fprintf(file, "%s\n", line);
    fclose(file);
}

void parser(char *dataset_path, FlightTable* f, GHashTable* arprt, GHashTable* arnvs, GHashTable *passageiros) {
    DIR *dir;
    struct dirent *entry;
    char reservations_path[100] = ""; 

    if ((dir = opendir(dataset_path)) == NULL) {
        perror("Erro ao abrir diretoria do dataset");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        char full_path[512];
        snprintf(full_path, sizeof(full_path), "%s/%s", dataset_path, entry->d_name);
        if (!strstr(entry->d_name, ".csv")) continue;
        if (strcmp(entry->d_name, "flights.csv") == 0) {
            lerCSV_Flights(f, full_path, arnvs);
        } 
        else if (strcmp(entry->d_name, "passengers.csv") == 0) {
            lerCSV_Passageiros(full_path, passageiros);
        } 
        else if (strcmp(entry->d_name, "airports.csv") == 0) {
            lerCSV_Aeroportos(arprt, full_path);
        } 
        else if (strcmp(entry->d_name, "aircrafts.csv") == 0) {
            lerCSV_Aeronaves(arnvs, full_path);
        } 
        else if (strcmp(entry->d_name, "reservations.csv") == 0) {
            strcpy(reservations_path, full_path);
        } 
        else {
            printf("Aviso: ficheiro %s não reconhecido, ignorado.\n", entry->d_name);
        }
    }

    if (strlen(reservations_path) > 0) {
        lerCSV_Reservations(reservations_path, passageiros, f);
    } else {
        fprintf(stderr, "Aviso: reservations.csv não encontrado no dataset.\n");
    }
    closedir(dir);
}