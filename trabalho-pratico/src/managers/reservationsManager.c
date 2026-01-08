#include <stdio.h>
#include "managers/flightsManager.h"
#include "managers/airportsManager.h"
#include "managers/passengersManager.h"
#include "managers/reservationsManager.h"
#include "utils/datetime.h"


void updateArrivalDeparture(FlightsManager* flights, AirportsManager* airports, char* flight_id){ // para a q1
    Status* status = getFlightStatus(flights, flight_id);
    if(isCancelled(status)) return;
    char* origin = getFlightOrigin(flights, flight_id);
    char* destination = getFlightDestination(flights, flight_id); 
    incrementADCounts(airports, origin, destination);
    free(origin);
    free(destination);
}

void updateNationalityCount(FlightsManager* flights, PassengersManager* passengers, char* document_number, char* flight_id){ // para a q6
    Status* status = getFlightStatus(flights, flight_id);
    if(isCancelled(status)) return;
    char* destination = getFlightDestination(flights, flight_id); 
    char* nationality = getPassengerManagerNationality(passengers, document_number);
    addAirportToNationality(passengers, nationality, destination);
    free(destination);
    free(nationality);
}

void newReservation(FlightsManager* flights, AirportsManager* airports, PassengersManager* passengers, 
                    char* flight_id1, char* flight_id2, char* documentnumber, char* price_str){
    // fazer os gets numa única função (ver a cena dos 2 voos)
    Date* departure;

    if(flight_id2 != NULL) departure = getFlightDeparture(flights, flight_id2);
    else departure = getFlightDeparture(flights,flight_id1);

    updateArrivalDeparture(flights, airports, flight_id1);
    if(flight_id2) updateArrivalDeparture(flights, airports, flight_id2);

    char* end;
    double price = strtod(price_str, &end);
    setTop10(passengers, documentnumber, price, departure); // considera-se apenas o primeiro voo? // para a q6

    if(flight_id2) updateNationalityCount(flights, passengers, documentnumber, flight_id1);
    else updateNationalityCount(flights, passengers, documentnumber, flight_id1);

    free(departure);
}