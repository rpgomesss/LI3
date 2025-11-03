#include "../../include/entidades/aeronaves.h"

#include <string.h>
#include <glib.h>

struct aeronave{
    char *identifier;
    char *manufacturer;
    char *model;
    int year;
    int capacity;
    int range;
};

Aeronave *createAeronave(){
    Aeronave *a = malloc(sizeof(Aeronave));
    a->identifier = NULL;
    a->manufacturer = NULL;
    a->model = NULL;
    a->year = 0;
    a->capacity = 0;
    a->range = 0;
    return a;
}

char *getIdentifier(const Aeronave *a){
    return(strdup(a->identifier));
}

void setIdentifier(Aeronave *a, const char *i){
    free(a->identifier);
    a->identifier = (strdup(i));
}

char *getManufacturer(const Aeronave *a){
    return(strdup(a->manufacturer));
}

void setManufacturer(Aeronave *a, const char *m){
    free(a->manufacturer);
    a->manufacturer = (strdup(m));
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

void destroyAeronave(gpointer aeronave){
    Aeronave *a = (Aeronave *) aeronave;
    free(a->identifier);
    free(a->manufacturer);
    free(a->model);
    free(a);
}