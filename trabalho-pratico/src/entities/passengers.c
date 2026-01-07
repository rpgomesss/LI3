#include <string.h>
#include <glib.h>

typedef struct passenger{
    char *documentNumber;
    char *firstName;
    char *lastName;
    char *dob;
    char *nationality;
    char* gender;
} Passenger;

Passenger *createPassenger(){
    Passenger *p = malloc(sizeof(Passenger));
    p->documentNumber = NULL;
    p->firstName = NULL;
    p->lastName = NULL;
    p->dob = NULL;
    p->nationality = NULL;
    p->gender = NULL;
    return p;
}

char *getPassengerDocumentNumber(const Passenger *p) {
    return p->documentNumber ? strdup(p->documentNumber) : NULL;
}

char *getPassengerFirstName(const Passenger *p) {
    return p->firstName ? strdup(p->firstName) : NULL;
}

char *getPassengerLastName(const Passenger *p) {
    return p->lastName ? strdup(p->lastName) : NULL;
}

char *getPassengerDob(const Passenger *p) {
    return p->dob ? strdup(p->dob) : NULL;
}

char *getPassengerNationality(const Passenger *p) {
    return p->nationality ? strdup(p->nationality) : NULL;
}

char *getPassengerGender(const Passenger *p) {
    return p->gender ? strdup(p->gender) : NULL;
}

void setPassengerDocumentNumber(Passenger *p, const char *doc) {
    free(p->documentNumber);
    p->documentNumber = doc ? strdup(doc) : NULL;
}

void setPassengerFirstName(Passenger *p, const char *fn) {
    free(p->firstName);
    p->firstName = fn ? strdup(fn) : NULL;
}

void setPassengerLastName(Passenger *p, const char *ln) {
    free(p->lastName);
    p->lastName = ln ? strdup(ln) : NULL;
}

void setPassengerDob(Passenger *p, const char *dob) {
    free(p->dob);
    p->dob = dob ? strdup(dob) : NULL;
}

void setPassengerNationality(Passenger *p, const char *nat) {
    free(p->nationality);
    p->nationality = nat ? strdup(nat) : NULL;
}

void setPassengerGender(Passenger *p, const char *g) {
    free(p->gender);
    p->gender = g ? strdup(g) : NULL;
}

void freePassenger(Passenger *p) {
    if (!p) return;

    free(p->documentNumber);
    free(p->firstName);
    free(p->lastName);
    free(p->dob);
    free(p->nationality);
    free(p->gender);
    free(p);
}
