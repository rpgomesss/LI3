#ifndef FLIGHTS_H
#define FLIGHTS_H

typedef struct datetime Datetime;
typedef enum status Status;
typedef struct flight Flight;

Flight* createFlight();

void destroyFlight(Flight* f);

//sets

void setFlight_id(Flight *f, char* fi);

void setDeparture(Flight *f, Datetime d);

void setActual_departure(Flight *f, Datetime ad);

void setArrival(Flight *f, Datetime a);

void setActual_arrival(Flight *f, Datetime aa);

void setGate(Flight *f, int g);

void setStatus(Flight *f, Status s);

void setOrigin(Flight *f, char* o);

void setDestination(Flight *f, char* d);

void setAircraft(Flight *f, char* a);

void setAirline(Flight *f, char *a);

void setTracking_url(Flight *f, char *url);

//gets

char* getFlight_id(Flight* f);

Datetime getDeparture(Flight* f);

Datetime getActual_departure(Flight* f);

Datetime getArrival(Flight* f);

Datetime getActual_arrival(Flight* f);

int getGate(Flight* f);

Status getStatus(Flight* f);

char* getOrigin(Flight* f);

char* getDestination(Flight* f);

char* getAircraft(Flight* f);

char* getAirline(Flight* f);

char* getTracking_url(Flight* f);

#endif
