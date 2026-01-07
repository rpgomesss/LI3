#include "parser.h"
#include "managers/passengersManager.h" 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>

int verifySquareBrackets(char *flightsIds){
    int length = strlen(flightsIds);
    if(flightsIds[0] != '[' || flightsIds[length-1] != ']') return 0;
    return 1;
}

char *removeSquareBrackets(char *field) {
    size_t length = strlen(field);

    if (length > 0 && field[0] == '[') {
        memmove(field, field + 1, length);
        length--;
    }
    if (length > 0 && field[length - 1] == ']') {
        field[length - 1] = '\0';
    }
    return field;
}

int verifyReservationId(const char *reservationId){
    int i, length = strlen(reservationId);
    if(length > 10) return  0;
    if(reservationId[0] != 'R') return 0;
    for(i=1; i<length ;i++){
        if(!isdigit(reservationId[i])) return 0;
    }
    return 1;
}

int verifyDocumentNumberReservations(char *documentNumber, PassengersManager *passengers){
    int length = strlen(documentNumber);
    if (length != 9) return 0;
    for(int i = 0 ; i < length ; i++){
        if(!isdigit(documentNumber[i])) return 0;
        if(documentNumber[i] == ' ') return 0;
    }
    if(!existsPassengers(passengers,documentNumber)) return 0;

    return 1;
}

char *removeSingleQuotes(char *field) {
    size_t length = strlen(field);
    if (length > 0 && field[0] == '\'') {
        memmove(field, field + 1, length);
        length--;
    }
    if (length > 0 && field[length - 1] == '\'') {
        field[length - 1] = '\0';
    }
    return field;
}

int existsFlightsAndConected(FlightsManager *flights, char *flightsIds) {
    char *ids = removeSquareBrackets(flightsIds);
    char *buffer = strdup(ids);
    char *state = NULL;
    char *actual = strtok_r(buffer, ",", &state);

    char *id1 = NULL, *id2 = NULL;
    int count = 0;

    while (actual) {
        g_strstrip(actual);
        removeSingleQuotes(actual);  
        if (count == 0)
            id1 = strdup(actual);
        else if (count == 1)
            id2 = strdup(actual);
        else { 
            free(buffer);
            free(id1);
            free(id2);
            return 0;
        }
        count++;
        actual = strtok_r(NULL, ",", &state);
    }

    int valid = 1;
    if (count == 1) {
        if (!existsFlight(flights, id1)) valid = 0;
    } else if (count == 2) {
        if (!existsFlight(flights, id1) || !existsFlight(flights, id2) ||
            !connectedFlights(flights, id1, id2)) valid = 0;
    } else valid = 0;

    free(buffer);
    free(id1);
    free(id2);
    return valid;
}

char **splitFlightsIds(char *flightsIds) {
    if (!flightsIds) return NULL;

    char *ids = removeSquareBrackets(flightsIds);
    if (!ids) return NULL;

    char *buffer = strdup(ids);
    if (!buffer) return NULL;

    char **res = malloc(sizeof(char *) * 3); // máx 2 + NULL
    if (!res) {
        free(buffer);
        return NULL;
    }

    res[0] = res[1] = res[2] = NULL;

    char *state = NULL;
    char *actual = strtok_r(buffer, ",", &state);
    int count = 0;

    while (actual) {
        if (count >= 2) {  // mais de 2 → inválido
            free(buffer);
            for (int i = 0; i < 2; i++)
                free(res[i]);
            free(res);
            return NULL;
        }

        g_strstrip(actual);
        removeSingleQuotes(actual);

        res[count++] = strdup(actual);
        actual = strtok_r(NULL, ",", &state);
    }

    if (count == 0) {
        free(buffer);
        free(res);
        return NULL;
    }

    res[count] = NULL;  // terminador obrigatório
    free(buffer);
    return res;
}


void parserReservas(char *line, PassengersManager *passengers, FlightsManager *flights, AirportsManager *airports) {
    char *buffer = strdup(line);
    char *state = NULL;

    char *actual = strtok_r(buffer, ",", &state);
    if (!actual){
        free(buffer);
        return;
    }

    char *reservationId = strdup(removeDoubleQuotes(actual));
    char *flightsIds = nextSafeField(&state);
    char *documentNumber = nextSafeField(&state);
    char *seat = nextSafeField(&state);
    char *price = nextSafeField(&state);
    char *extraLuggage = nextSafeField(&state);
    char *priorityBoarding = nextSafeField(&state);
    char *qrCode = nextSafeField(&state);

    int valid = 1;

    if (!existsFlightsAndConected(flights, flightsIds)) valid = 0;
    if (!verifyReservationId(reservationId)) valid = 0;
    if (!verifyDocumentNumberReservations(documentNumber, passengers)) valid = 0;
    if (!valid) addErrorsFile("reservations_errors.csv",line);

    char **flights_ids = splitFlightsIds(flightsIds);
    char *flight_id1 = flights_ids[0];
    char *flight_id2 = flights_ids[1];
    
    if (valid) newReservation(flights, airports, passengers, flight_id1, flight_id2, documentNumber, price);

    free(flight_id1);
    free(flight_id2);
    free(flights_ids);
    free(reservationId);
    free(flightsIds);
    free(documentNumber);
    free(seat);
    free(price);
    free(extraLuggage);
    free(priorityBoarding);
    free(qrCode);
    free(buffer);
}

void lerCSVReservations(const char *file, PassengersManager *passengers, FlightsManager *flights, AirportsManager *airports) {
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
        parserReservas(line, passengers, flights, airports);
    }

    free(line);
    fclose(f);
}