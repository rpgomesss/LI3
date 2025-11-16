#include "entities/aircrafts.h"

#include <string.h>
#include <glib.h>

typedef struct aircraft{
    char *identifier;
    char *manufacturer;
    char *model;
    int year;
    int capacity;
    int range;
} Aircraft;

Aircraft *createAircraft(){
    Aircraft *a = malloc(sizeof(Aircraft));
    a->identifier = NULL;
    a->manufacturer = NULL;
    a->model = NULL;
    a->year = 0;
    a->capacity = 0;
    a->range = 0;
    return a;
}

char *getIdentifier(const Aircraft *a){
    return(strdup(a->identifier));
}

void setIdentifier(Aircraft *a, const char *i){
    free(a->identifier);
    a->identifier = (strdup(i));
}

char *getManufacturer(const Aircraft *a){
    return(strdup(a->manufacturer));
}

void setManufacturer(Aircraft *a, const char *m){
    free(a->manufacturer);
    a->manufacturer = (strdup(m));
}

char *getModel(const Aircraft *a){
    return(strdup(a->model));
}

void setModel(Aircraft *a, const char *m){
    free(a->model);
    a->model = (strdup(m));
}

int getYear(const Aircraft *a){
    return(a->year);
}

void setYear(Aircraft *a, const int y){
    a->year = y;
}

int getCapacity(const Aircraft *a){
    return(a->capacity);
}

void setCapacity(Aircraft *a, const int c){
    a->capacity = c;
}

int getRange(const Aircraft *a){
    return(a->range);
}

void setRange(Aircraft *a, const int r){
    a->range = r;
}

void destroyAircraft(gpointer aircraft){
    Aircraft *a = (Aircraft *) aircraft;
    free(a->identifier);
    free(a->manufacturer);
    free(a->model);
    free(a);
}