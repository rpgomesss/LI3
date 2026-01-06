#include <string.h>
#include <glib.h>

typedef struct passenger Passenger;

Passenger *createPassenger();

char *getPassengerDocumentNumber(const Passenger *p);

char *getPassengerFirstName(const Passenger *p);

char *getPassengerLastName(const Passenger *p);

char *getPassengerDob(const Passenger *p);

char *getPassengerNationality(const Passenger *p);

char *getPassengerGender(const Passenger *p);

void setPassengerDocumentNumber(Passenger *p, char* doc);

void setPassengerFirstName(Passenger *p, const char *fn);

void setPassengerLastName(Passenger *p, const char *ln);

void setPassengerDob(Passenger *p, const char *dob);

void setPassengerNationality(Passenger *p, const char *nat);

void setPassengerGender(Passenger *p, const char *g);

void freePassenger(Passenger *p);
