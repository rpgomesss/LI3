#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils/datetime.h"
#include "utils/status.h"

typedef struct flight {
    char flight_id[8]; 
    Datetime* departure;
    Datetime* actual_departure;
    Datetime* arrival;
    Datetime* actual_arrival;
    int gate;
    Status* status;
    char origin[4]; 
    char destination[4];
    char aircraft[9];
    char* airline;
    char* tracking_url;
} Flight;

Flight* createFlight() {
    Flight *f = malloc(sizeof(Flight));
    if (!f) return NULL;
    memset(f, 0, sizeof(Flight));
    f->status = setInicialStatus();
    return f;
}

void setFlightId(Flight *f, char* fi){
    strncpy(f->flight_id, fi, 7);
    f->flight_id[7] = '\0';
} 

void setDeparture(Flight *f, Datetime* d){
    f->departure = d; 
}

void setActualDeparture(Flight *f, Datetime* ad){
    f->actual_departure = ad; 

}
void setArrival(Flight *f, Datetime* a){ 
    f->arrival = a; 
}

void setActualArrival(Flight *f, Datetime* aa){ 
    f->actual_arrival = aa;
}

void setGate(Flight *f, int g){ 
    f->gate = g; 
}

void setStatus(Flight *f, Status* s){ 
    if (!f) return;
    if (f->status) free(f->status);
    f->status = s;
}

void setOrigin(Flight *f, char* o){
    strncpy(f->origin, o, 3);
    f->origin[3] = '\0';
}

void setDestination(Flight *f, char* d){
    strncpy(f->destination, d, 3);
    f->destination[3] = '\0';
}

void setAircraft(Flight *f, char* a){
    strncpy(f->aircraft, a, 8);
    f->aircraft[8] = '\0';
}

void setAirline(Flight *f, char *a){
    if (!f || !a) return;
    if (f->airline) free(f->airline);
    f->airline = malloc(strlen(a) + 1);
    strcpy(f->airline, a);
}

void setTrackingUrl(Flight *f, char *url){
    if (!f || !url) return;
    if (f->tracking_url) free(f->tracking_url);
    f->tracking_url = malloc(strlen(url) + 1);
    strcpy(f->tracking_url, url);
}

char* getFlightId(Flight *f){
    return strdup(f->flight_id);
}

Datetime* getDeparture(Flight *f){ 
    return f->departure; 
}

Datetime* getActualDeparture(Flight *f){ 
    return f->actual_departure; 
}

Datetime* getArrival(Flight *f){ 
    return f->arrival; 
}

Datetime* getActualArrival(Flight *f){ 
    return f->actual_arrival; 
}

int getGate(Flight *f){ 
    return f->gate; 
}

Status* getStatus(Flight *f){ 
    return f->status; 
}

char* getOrigin(Flight *f){ 
    return strdup(f->origin); 
}

char* getDestination(Flight *f){ 
    return strdup(f->destination); 
}

char* getAircraft(Flight *f){ 
    return strdup(f->aircraft); 
}

char* getAirline(Flight *f){  
    if (f->airline) return strdup(f->airline);
    else return NULL; 
}

char* getTrackingUrl(Flight *f){ 
    if (f->tracking_url) return strdup(f->tracking_url);
    else return NULL; 
}

void destroyFlight(Flight *f){
    if (!f) return;
    free(f->airline);
    free(f->status);
    free(f->tracking_url);
    destroyDatetime(f->departure);
    destroyDatetime(f->arrival);
    destroyDatetime(f->actual_departure);
    free(f);
}
