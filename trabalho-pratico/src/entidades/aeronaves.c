#include "../../include/entidades/aeronaves.h"

#include <string.h>
#include <stdlib.h>

struct aeronave{
    int identifier;
    char *manufactuer;
    char *model;
    int year;
    int capacity;
    int range;
};

Aeronave *createAeronave(){
    Aeronave *a = malloc(sizeof(Aeronave));
    return a;
}

int getIdentifier(const Aeronave *a){
    return(a->identifier);
}

void setIdentifier(Aeronave *a, const int i){
    a->identifier = i;
}

char *getManufactuer(const Aeronave *a){
    return(strdup(a->manufactuer));
}

void setManufactuer(Aeronave *a, const char *m){
    free(a->manufactuer);
    a->manufactuer = (strdup(m));
}

char *getModel(const Aeronave *a){
    return(strdup(a->model));
}

void setModel(Aeronave *a, const char *m){
    free(a->model);
    a->model = (strdup(m));
}

int getYear(const Aeronave *a){
    return(a->year);
}

void setYear(Aeronave *a, const int y){
    a->year = y;
}

int getCapacity(const Aeronave *a){
    return(a->capacity);
}

void setCapacity(Aeronave *a, const int c){
    a->capacity = c;
}

int getRange(const Aeronave *a){
    return(a->range);
}

void setRange(Aeronave *a, const int r){
    a->range = r;
}

void destroyAeronave(Aeronave *a){
    free(a->identifier);
    free(a->manufactuer);
    free(a->model);
    free(a);
}