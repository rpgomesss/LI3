#include "parser.h"
#include "managers/aircraftsManager.h"

#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <glib.h>

char *nextField(char **state) {
    char *actual = strtok_r(NULL, ",", state);
    if (!actual) return NULL;
    return strdup(removeDoubleQuotes(actual));
}

int verifyYear(char *year) {
    int length = strlen(year);
    if (length != 4 ) return 0;
    for (int i = 0; i < length; i++) {
        if (year[i] < '0' || year[i] > '9') return 0;
    }
    if (atoi(year) > 2025) return 0;
    return 1;
}

void parserAircrafts(AircraftsManager *t, char *line) {
    int verify = 1;
    char *buffer = strdup(line);
    char *state = NULL;

    char *actual = strtok_r(buffer, ",", &state);
    if (!actual) {
        free(buffer);
        return;
    }

    char *identifier = strdup(removeDoubleQuotes(actual));
    char *manufacturer = nextField(&state);
    char *model = nextField(&state);

    actual = strtok_r(NULL, ",", &state);
    if (!verifyYear(removeDoubleQuotes(actual))) verify = 0;
    int year = 0;
    if (actual != NULL) {
        year = atoi(removeDoubleQuotes(actual));
    }

    actual = strtok_r(NULL, ",", &state);
    int capacity = 0;
    if (actual != NULL) {
        capacity = atoi(removeDoubleQuotes(actual));
    }

    actual = strtok_r(NULL, ",", &state);
    int range = 0;
    if (actual != NULL) {
        range = atoi(removeDoubleQuotes(actual));
    }

    if (verify){
        insertHashTableAircrafts(t, identifier, manufacturer, model, year, capacity, range);

        free(identifier);
        free(manufacturer);
        free(model);
        free(buffer);
    }
    else{
        addErrorsFile("aircrafts_errors.csv", line);

        free(identifier);
        free(manufacturer);
        free(model);
        free(buffer);
    }
}

void lerCSVAircrafts(AircraftsManager *t, const char *file) {
    FILE *f = fopen(file, "r");
    if (!f) {
        perror("Erro ao abrir ficheiro");
        return;
    }

    char *line = NULL;
    size_t length = 0;

    getline(&line, &length, f);

    while (getline(&line, &length, f) != -1) {
        line[strcspn(line, "\n")] = '\0';
        parserAircrafts(t, line);
    }

    free(line);
    fclose(f);
}