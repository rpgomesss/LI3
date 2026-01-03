#include "catalog.h"

struct catalog {
    FlightsManager *flights;
    AirportsManager *airports;
    AircraftsManager *aircrafts;     
    PassengersManager *passengers;     
    ReservationsManager *reservations;   
};

Catalog* createCatalog() {
    Catalog *cat = malloc(sizeof(Catalog));
    
    cat->flights = createFlightsManager();
    cat->airports = createAirportsManager();
    cat->aircrafts = createAircraftsManager();
    cat->passengers = createPassengersManager();    
    cat->reservations = createReservationsManager();                         // Futuro
    
    return cat;
}

void finalizeCatalog(Catalog *cat) {
    if (!cat) return;

    if (cat->flights) {
        finalizeAirlineStats(cat->flights); //possivel funçao errada
    } 
}

FlightsManager* getFlightsManager(Catalog *cat) {
    return cat ? cat->flights : NULL;
}

AirportsManager* getAirportsManager(Catalog *cat) {
    return cat ? cat->airports : NULL;
}

AircraftsManager* getAircraftsManager(Catalog *cat) {
    return cat ? cat->aircrafts : NULL;
}

PassengersManager* getPassengersManager(Catalog *cat) {
    return cat ? cat->passengers : NULL;
}

ReservationsManager* getReservationsManager(Catalog *cat) {
    return cat ? cat->reservations : NULL;
}

void destroyCatalog(Catalog *cat) {
    if (!cat) return;
    
    if (cat->flights) destroyFlightTable(cat->flights);
    if (cat->airports) destroyAirportsManager(cat->airports);
    if (cat->aircrafts) destroyAircraftsManager(cat->aircrafts);
    if (cat->passengers) destroyPassengersManager(cat->passengers);
    if (cat->reservations) destroyReservationsManager(cat->passengers);

    
    free(cat);
}