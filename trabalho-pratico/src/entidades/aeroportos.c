#include "../../include/entidades/aeroportos.h"

#include <string.h>
#include <stdlib.h>
#include <glib.h>

typedef struct aeroporto {
    char *code;
    char *name;
    char *city;
    char *country;
    double latitude;
    double longitude;
    char *icao;
    char *type;
} Aeroporto;

Aeroporto* createAeroporto(){
    Aeroporto *a = malloc(sizeof(Aeroporto));
    a->code = NULL;
    a->name = NULL;
    a->city = NULL;
    a->country = NULL;
    a->latitude = 0;
    a->longitude = 0;
    a->icao = NULL;
    a->type = NULL;

    return a;
}

char* getCode(const Aeroporto *a){
    return(strdup(a->code));
}

void setCode(Aeroporto *a, const char *c){
    free(a->code);
    a->code = strdup(c);
}

char* getName(const Aeroporto *a){
    return(strdup(a->name));
}

void setName(Aeroporto *a, const char *n){
    free(a->name);
    a->name = strdup(n);
}

char* getCity(const Aeroporto *a){
    return(strdup(a->city));
}

void setCity(Aeroporto *a, const char *c){
    free(a->city);
    a->city = strdup(c);
}

char* getCountry(const Aeroporto *a){
    return(strdup(a->country));
}

void setCountry(Aeroporto *a, const char *c){
    free(a->country);
    a->country = strdup(c);
}

double getLatitude(const Aeroporto *a){
    return(a->latitude);
}

void setLatitude(Aeroporto *a, const double l){
    a->latitude = l;
}

double getLongitude(const Aeroporto *a){
    return(a->longitude);
}

void setLongitude(Aeroporto *a, const double l){
    a->longitude = l;
}

char* getIcao(const Aeroporto *a){
    return(strdup(a->icao));
}

void setIcao(Aeroporto *a, const char *i){
    free(a->icao);
    a->icao = strdup(i);
}

char* getType(const Aeroporto *a){
    return(strdup(a->type));
}

void setType(Aeroporto *a, const char *t){
    free(a->type);
    a->type = strdup(t);
}

void destroyAeroporto(gpointer aeroporto){
    Aeroporto *a = (Aeroporto*) aeroporto;
    free(a->code);
    free(a->name);
    free(a->city);
    free(a->country);
    free(a->icao);
    free(a->type);
    free(a);
}