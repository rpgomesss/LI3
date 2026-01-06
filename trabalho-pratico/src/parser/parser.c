#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <glib.h>
#include "parser.h"

#include <stdio.h>
#include "parser.h"
#include "catalog.h"

void parser(Catalog *catalog, char *filenames[5]) {
    if (!catalog || !filenames) return;

    AirportsManager   *airports   = getAirportsManager(catalog);
    AircraftsManager  *aircrafts  = getAircraftsManager(catalog);
    FlightsManager    *flights    = getFlightsManager(catalog);
    PassengersManager *passengers = getPassengersManager(catalog);

    if (filenames[0])
        lerCSVAirports(airports, filenames[0]);

    if (filenames[1])
        lerCSVAircrafts(aircrafts, filenames[1]);

    if (filenames[2])
        lerCSVFlights(flights, filenames[2], aircrafts);

    if (filenames[3])
        lerCSVPassengers(filenames[3], passengers);

    if (filenames[4])
        lerCSVReservations(filenames[4], passengers, flights, aircrafts);
}


