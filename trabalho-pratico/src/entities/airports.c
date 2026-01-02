#include "entities/airports.h"

#include <string.h>
#include <stdlib.h>
#include <glib.h>

struct airport {
    char *code;
    char *name;
    char *city;
    char *country;
    double latitude;
    double longitude;
    char *icao;
    char *type;
    int arrivalPassengers;
    int departurePassengers;
};

Airport* createAirport(){
    Airport *a = malloc(sizeof(Airport));
    a->code = NULL;
    a->name = NULL;
    a->city = NULL;
    a->country = NULL;
    a->latitude = 0;
    a->longitude = 0;
    a->icao = NULL;
    a->type = NULL;
    a->arrivalPassengers = 0;
    a ->departurePassengers = 0;

    return a;
}

char* getCode(const Airport *a){
    return(strdup(a->code));
}

void setCode(Airport *a, const char *c){
    free(a->code);
    a->code = strdup(c);
}

char* getName(const Airport *a){
    return(strdup(a->name));
}

void setName(Airport *a, const char *n){
    free(a->name);
    a->name = strdup(n);
}

char* getCity(const Airport *a){
    return(strdup(a->city));
}

void setCity(Airport *a, const char *c){
    free(a->city);
    a->city = strdup(c);
}

char* getCountry(const Airport *a){
    return(strdup(a->country));
}

void setCountry(Airport *a, const char *c){
    free(a->country);
    a->country = strdup(c);
}

double getLatitude(const Airport *a){
    return(a->latitude);
}

void setLatitude(Airport *a, const double l){
    a->latitude = l;
}

double getLongitude(const Airport *a){
    return(a->longitude);
}

void setLongitude(Airport *a, const double l){
    a->longitude = l;
}

char* getIcao(const Airport *a){
    return(strdup(a->icao));
}

void setIcao(Airport *a, const char *i){
    free(a->icao);
    a->icao = strdup(i);
}

char* getType(const Airport *a){
    return(strdup(a->type));
}

void setType(Airport *a, const char *t){
    free(a->type);
    a->type = strdup(t);
}

int getArrivalPassengers(const Airport *a){
    return(a->arrivalPassengers);
}

void addArrivalPassengers(Airport *a) {
    a->arrivalPassengers++;
}

int getDeparturePassengers(const Airport *a){
    return(a->departurePassengers);
}

void addDeparturePassengers(Airport *a) {
    a->departurePassengers++;
}

void destroyAirport(Airport *a){
    free(a->code);
    free(a->name);
    free(a->city);
    free(a->country);
    free(a->icao);
    free(a->type);
    free(a);
}
