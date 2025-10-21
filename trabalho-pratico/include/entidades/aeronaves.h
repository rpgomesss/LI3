#ifndef AERONAVES_H
#define AERONAVES_H 

typedef struct aeronave Aeronave;

Aeronave *createAeronave();

int getIdentifier(const Aeronave *a);

void setIdentifier(Aeronave *a, const int i);

char *getManufactuer(const Aeronave *a);

void setManufactuer(Aeronave *a, const char *m);

char *getModel(const Aeronave *a);

void setModel(Aeronave *a, const char *m);

int getYear(const Aeronave *a);

void setYear(Aeronave *a, const int y);

int getCapacity(const Aeronave *a);

void setCapacity(Aeronave *a, const int c);

int getRange(const Aeronave *a);

void setRange(Aeronave *a, const int r);

void destroyAeronave(Aeronave *a);

#endif