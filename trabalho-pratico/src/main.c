#include <stdio.h>
#include <glib.h>
#include "managers/aircraftsManager.h"
#include "managers/airportsManager.h"
#include "managers/flightsManager.h"
#include "managers/passengersManager.h"
#include "parser.h"
#include "queries.h"

int main(int argc, char** argv) {

/*   if (argc == 3) {
    printf("\nMain Program\n");

    FlightTable* f = createFlightTable();
    AirportsManager* airports = createAirportsManager();
    GHashTable* aircrafts = createHashTableAircrafts();
    GHashTable *passengers = createHashTablePassengers();

    char* dataset_path = argv[1];
    char* queries_file = argv[2];
    parser(dataset_path, f, airports, aircrafts, passengers);
    closeAllErrorFiles();
    queries(queries_file, f, airports, aircrafts);

    destroyFlightTable(f);
    destroyHashTableAircrafts(aircrafts);
    destroyAirportsManager(airports);
    destroyHashTablePassengers(passengers);

  } else {
    printf("Invalid number of arguments\n");
    return 1;
  } */

  return 0;
} 