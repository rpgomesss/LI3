#include "../../include/entidades/aeroportos.h"

#include <string.h>
#include <stdlib.h>

struct aeroporto{
    char *code;
    char *name;
    char *city;
    char *country;
    double latitude;
    double longitude;
    char *icao;
    char *type;
};

Aeroporto *createAeroporto(){
    Aeroporto *a = malloc(sizeof(Aeroporto));

    return a;
}

char *getCode(const Aeroporto *a){
    return(strdup(a->code));
}

void setCode(Aeroporto *a, const char *c){
    free(a->code);
    a->code = strdup(c);
}

char *getName(const Aeroporto *a){
    return(strdup(a->name));
}

void setName(Aeroporto *a, const char *n){
    free(a->name);
    a->name = strdup(n);
}

char *getCity(const Aeroporto *a){
    return(strdup(a->city));
}

void setCity(Aeroporto *a, const char *c){
    free(a->city);
    a->city = strdup(c);
}

char *getCountry(const Aeroporto *a){
    return(strdup(a->country));
}

void setCountry(Aeroporto *a, const char *c){
    free(a->country);
    a->country = strdup(c);
}

double getLatitude(Aeroporto *a){
    return(a->latitude);
}

void setLatitude(Aeroporto *a, const double l){
    a->latitude = l;
}

double getLongitude(Aeroporto *a){
    return(a->longitude);
}

void setLongitude(Aeroporto *a, const double l){
    a->longitude = l;
}

char *getIcao(const Aeroporto *a){
    return(strdup(a->icao));
}

void setIcao(Aeroporto *a, const char *i){
    free(a->icao);
    a->icao = strdup(i);
}

char *getType(const Aeroporto *a){
    return(strdup(a->type));
}

void setType(Aeroporto *a, const char *t){
    free(a->type);
    a->type = strdup(t);
}

void destroyAeroportos(Aeroporto *a){
    if(!a) return;
    free(a->code);
    free(a->name);
    free(a->city);
    free(a->country);
    free(a->icao);
    free(a->type);
    free(a);
}