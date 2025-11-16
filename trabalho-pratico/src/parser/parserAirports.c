#include "managers/airportsManager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>

char *removeDoubleQuotes(char *field) {
    size_t length = strlen(field);

    if (length > 0 && field[0] == '"') {
        memmove(field, field + 1, length);
        length--;
    }
    if (length > 0 && field[length - 1] == '"') {
        field[length - 1] = '\0';
    }
    return field;
}

char *nextSafeField(char **state) {
    char *field = strtok_r(NULL, ",", state);
    if (!field) return NULL;

    if (field[0] == '"' && field[strlen(field) - 1] != '"') {
        char buffer[512] = "";
        strcat(buffer, field);

        while ((field = strtok_r(NULL, ",", state))) {
            strcat(buffer, ",");
            strcat(buffer, field);
            if (field[strlen(field) - 1] == '"') break;
        }

        return strdup(removeDoubleQuotes
        (buffer));
    }

    return strdup(removeDoubleQuotes
    (field));
}

int verifyAirportType(const char *type){
    const char *validTypes[] = {
        "small_airport",
        "medium_airport",
        "large_airport",
        "heliport",
        "seaplane_base"
    };    
    
    for (int i = 0; i < 5; i++){
        if (strcmp(type,validTypes[i]) == 0) return 1;
    }
    return 0;
}

int verifyCharacters (const char *field){
    int dot = 0, digitsBeforeDot = 0, digitsAfterDot = 0;
    const char *buffer = field;

    if (*buffer == '-') buffer++;
    while (*buffer) {
        if (*buffer == '.') {
            if (dot) return 0;
            dot = 1;
        } else if (isdigit(*buffer)) {
            if (dot) digitsAfterDot++;
            else digitsBeforeDot++;
        } else {
            return 0;
        }
        buffer++;
    }
    if (digitsBeforeDot < 1 || digitsAfterDot < 1 || digitsAfterDot > 8) return 0;
    return 1;
}

int verifyLatitudeLongitude(const char *latitude, double latitudeValue, const char *longitude, double longitudeValue){
    if ((latitudeValue < -90 || latitudeValue > 90) 
         || (longitudeValue < -180 || longitudeValue > 180)) return 0;
    
    if(!verifyCharacters(latitude) || !verifyCharacters(longitude)) return 0;

    return 1;
}

int verifyCode (const char *code){
    if (!code || strlen(code) != 3) return 0;
    for (int i = 0; i < 3; i++) {
        if (code[i] < 'A' || code[i] > 'Z') return 0;
    }
    return 1;
}

void parserAirports(GHashTable *t, const char *line) {
    char *buffer = strdup(line);
    char *state = NULL;

    char *actual = strtok_r(buffer, ",", &state);
    if (!actual){
        free(buffer);
        return;
    }

    char *code = strdup(removeDoubleQuotes
    (actual));
    char *name = nextSafeField(&state);
    char *city = nextSafeField(&state);
    char *country = nextSafeField(&state);
    char *latitudeStr = nextSafeField(&state);
    char *longitudeStr = nextSafeField(&state);
    char *icao = nextSafeField(&state);
    char *type = nextSafeField(&state);

    double latitude = atof(latitudeStr);
    double longitude = atof(longitudeStr);

    int valid = 1;

    if (!verifyCode(code)) valid = 0;
    if (!verifyAirportType(type)) valid = 0;
    if (!verifyLatitudeLongitude(latitudeStr, latitude, longitudeStr, longitude)) valid = 0;

    if (!valid) {
        FILE *errors = fopen("resultados/airports_errors.csv", "a");
        if (errors) {
            fprintf(errors, "%s\n", line);
            fclose(errors);
        } else {
            perror("Erro ao abrir airports_errors.csv");
        }
    } else {
        insertHashTableAirports(t, code, name, city, country, latitude, longitude, icao, type);
    }

    free(code);
    free(name);
    free(city);
    free(country);
    free(latitudeStr);
    free(longitudeStr);
    free(icao);
    free(type);
    free(buffer);
}

void lerCSVAirports(GHashTable *t, const char *file) {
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
        parserAirports(t, line);
    }

    free(line);
    fclose(f);
}