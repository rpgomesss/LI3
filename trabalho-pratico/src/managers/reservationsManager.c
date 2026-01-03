#include <stdio.h>
#include "managers/flightsManager.h"
#include "managers/airportsManager.h"
#include "managers/passengersManager.h"
#include "managers/reservationsManager.h"

void updateArrivalDeparture(FlightsManager* flights, AirportsManager* airports, char* flight_id){ // para a q1
    // verificar se o voo não está cancelado ? 
    char* origin = getFlightOrigin(flights, flight_id);
    char* destination = getFlightDestination(flights, flight_id); 
    incrementADCounts(airports, origin, destination);
}

void updateNationalityCount(FlightsManager* flights, PassengerManager* passengers, char* document_number, char* flight_id){ // para a q6
    // verificar se o voo não está cancelado ? 
    char* destination = getFlightDestination(flights, flight_id); 
    char* nationality = getPassengerNationality(passengers, document_number);
    setNationalityDestination(passengers, nationality, destination);
}

void newReservation(FlightsManager* flights, AirportsManager* airports, PassengerManager* passengers, 
                    char* flight_id1, char* flight_id2, char* documentnumber, char* price){
    // fazer os gets numa única função (ver a cena dos 2 voos)
    char* departure = getFlightDeparture(flights, flight_id2);
    
    updateArrivalDeparture(flights, airports, flight_id1);
    if(flight_id2) updateArrivalDeparture(flights, airports, flight_id2);

    setTop10(passengers, documentnumber, price, departure); // considera-se apenas o primeiro voo? // para a q6

    updateNationalityCount(flights, passengers, documentnumber, flight_id1);
    if(flight_id2) updateNationalityCount(flights, passengers, documentnumber, flight_id1);
}