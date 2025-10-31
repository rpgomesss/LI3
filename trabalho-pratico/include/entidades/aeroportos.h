#ifndef AEROPORTOS_H
#define AEROPORTOS_H
#include <glib.h>

typedef struct aeroporto Aeroporto;

Aeroporto* createAeroporto();
void destroyAeroporto(gpointer aeroporto);

// Getters
char* getCode(const Aeroporto *a);
char* getName(const Aeroporto *a);
char* getCity(const Aeroporto *a);
char* getCountry(const Aeroporto *a);
double getLatitude(const Aeroporto *a);
double getLongitude(const Aeroporto *a);
char* getIcao(const Aeroporto *a);
char* getType(const Aeroporto *a);

// Setters
void setCode(Aeroporto *a, const char *c);
void setName(Aeroporto *a, const char *n);
void setCity(Aeroporto *a, const char *c);
void setCountry(Aeroporto *a, const char *c);
void setLatitude(Aeroporto *a, double l);
void setLongitude(Aeroporto *a, double l);
void setIcao(Aeroporto *a, const char *i);
void setType(Aeroporto *a, const char *t);


#endif