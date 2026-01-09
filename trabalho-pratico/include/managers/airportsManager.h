#ifndef AIRPORTS_MANAGER_H
#define AIRPORTS_MANAGER_H

#include "entities/airports.h"

typedef struct airportsManager AirportsManager;

/**
 * @brief Creates a new airports manager.
 * 
 * @return A pointer to the newly created airports manager.
 */
AirportsManager* createAirportsManager();

/**
 * @brief Inserts an airport into the manager.
 * 
 * @param t Pointer to the airports manager.
 * @param code Airport code.
 * @param name Airport name.
 * @param city Airport city.
 * @param country Airport country.
 * @param latitude Airport latitude.
 * @param longitude Airport longitude.
 * @param icao Airport ICAO code.
 * @param type Airport type.
 */
void insertAirport(AirportsManager *t, char *code, char *name, char *city, 
    char *country, double latitude, double longitude, char *icao, char *type);

/**
 * @brief Destroys the airports manager.
 * 
 * @param t Pointer to the airports manager.
 */
void destroyAirportsManager(AirportsManager *t);

/**
 * @brief Gets airport data by airport code.
 *
 * @param t Pointer to the airports manager.
 * @param code Airport code.
 * @param out_code Pointer to store the airport code.
 * @param out_name Pointer to store the airport name.
 * @param out_city Pointer to store the airport city.
 * @param out_country Pointer to store the airport country.
 * @param out_type Pointer to store the airport type.
 * @param out_arrivals Pointer to store the arrival passengers count.
 * @param out_departures Pointer to store the departure passengers count.
 *
 * @return 1 if the airport was found, 0 otherwise.
 */
int getAirportsManagerData(AirportsManager *t, const char *code,
    char **out_code, char **out_name, char **out_city, char **out_country,
    char **out_type, int *out_arrivals, int *out_departures) ;
    
/**
 * @brief Increments arrival and departure passenger counters for the
 * destination and origin airports respectively.
 *
 * @param t Pointer to the airports manager.
 * @param origin Origin airport code.
 * @param destination Destination airport code.
 */
void incrementADCounts(AirportsManager *t, char *origin, char *destination);

/**
 * @brief Gets the name of an airport.
 *
 * @param m Pointer to the airports manager.
 * @param code Airport code to search.
 * @return A copy of the airport name string, or NULL if not found. Caller must free.
 */
char* getAirportName(AirportsManager *m, const char *code);

/**
 * @brief Gets the city of an airport.
 *
 * @param m Pointer to the airports manager.
 * @param code Airport code to search.
 * @return A copy of the airport city string, or NULL if not found. Caller must free.
 */
char* getAirportCity(AirportsManager *m, const char *code);

/**
 * @brief Gets the country of an airport.
 *
 * @param m Pointer to the airports manager.
 * @param code Airport code to search.
 * @return A copy of the airport country string, or NULL if not found. Caller must free.
 */
char* getAirportCountry(AirportsManager *m, const char *code);


#endif