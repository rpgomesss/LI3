#ifndef AIRPORTS_H
#define AIRPORTS_H

#include <glib.h>

typedef struct airport Airport;

/**
 * @brief Creates and initializes a new Airport structure.
 * 
 * @return A pointer to the newly created Airport structure.
 */
Airport* createAirport();

/**
 * @brief Frees the memory allocated for an Airport structure.
 * 
 * @param airport A pointer to the Airport structure to be destroyed.
 */
void destroyAirport(Airport *a);

// Getters

/**
 * @brief Retrieves the IATA code of the airport.
 * 
 * @param a A pointer to the Airport structure.
 * @return A string containing the IATA code of the airport.
 */
char* getCode(const Airport *a);  
  
/**
 * @brief Retrieves the name of the airport.
 * 
 * @param a A pointer to the Airport structure.
 * @return A string containing the name of the airport.
 */
char* getName(const Airport *a);  
  
/**
 * @brief Retrieves the city where the airport is located.
 * 
 * @param a A pointer to the Airport structure.
 * @return A string containing the city of the airport.
 */
char* getCity(const Airport *a);  
  
/**
 * @brief Retrieves the country where the airport is located.
 * 
 * @param a A pointer to the Airport structure.
 * @return A string containing the country of the airport.
 */
char* getCountry(const Airport *a);  
  
/**
 * @brief Retrieves the latitude of the airport's location.
 * 
 * @param a A pointer to the Airport structure.
 * @return A double representing the latitude of the airport.
 */
double getLatitude(const Airport *a);  
  
/**
 * @brief Retrieves the longitude of the airport's location.
 * 
 * @param a A pointer to the Airport structure.
 * @return A double representing the longitude of the airport.
 */
double getLongitude(const Airport *a);  
  
/**
 * @brief Retrieves the ICAO code of the airport.
 * 
 * @param a A pointer to the Airport structure.
 * @return A string containing the ICAO code of the airport.
 */
char* getIcao(const Airport *a);  
  
/**
 * @brief Retrieves the type of the airport.
 * 
 * @param a A pointer to the Airport structure.
 * @return A string containing the type of the airport.
 */
char* getType(const Airport *a);  
  
// Setters  

/**
 * @brief Sets the IATA code of the airport.
 * 
 * @param a A pointer to the Airport structure.
 * @param c A string containing the new IATA code.
 */
void setCode(Airport *a, const char *c);  
  
/**
 * @brief Sets the name of the airport.
 * 
 * @param a A pointer to the Airport structure.
 * @param n A string containing the new name of the airport.
 */
void setName(Airport *a, const char *n);  
  
/**
 * @brief Sets the city where the airport is located.
 * 
 * @param a A pointer to the Airport structure.
 * @param c A string containing the new city of the airport.
 */
void setCity(Airport *a, const char *c);  
  
/**
 * @brief Sets the country where the airport is located.
 * 
 * @param a A pointer to the Airport structure.
 * @param c A string containing the new country of the airport.
 */
void setCountry(Airport *a, const char *c);  
  
/**
 * @brief Sets the latitude of the airport's location.
 * 
 * @param a A pointer to the Airport structure.
 * @param l A double representing the new latitude of the airport.
 */
void setLatitude(Airport *a, double l);  
  
/**
 * @brief Sets the longitude of the airport's location.
 * 
 * @param a A pointer to the Airport structure.
 * @param l A double representing the new longitude of the airport.
 */
void setLongitude(Airport *a, double l);  
  
/**
 * @brief Sets the ICAO code of the airport.
 * 
 * @param a A pointer to the Airport structure.
 * @param i A string containing the new ICAO code.
 */
void setIcao(Airport *a, const char *i);  
  
/**
 * @brief Sets the type of the airport.
 * 
 * @param a A pointer to the Airport structure.
 * @param t A string containing the new type of the airport.
 */
void setType(Airport *a, const char *t); 

/**
 * @brief Gets the number of arriving passengers.
 * 
 * @param a A pointer to the Airport structure.
 * @return The number of arriving passengers.
 */
int getArrivalPassengers(const Airport *a);

/**
 * @brief Adds one arriving passenger.
 * 
 * @param a A pointer to the Airport structure.
 */
void addArrivalPassengers(Airport *a);

/**
 * @brief Gets the number of departing passengers.
 * 
 * @param a A pointer to the Airport structure.
 * @return The number of departing passengers.
 */
int getDeparturePassengers(const Airport *a);

/**
 * @brief Adds one departing passenger.
 * 
 * @param a A pointer to the Airport structure.
 */
void addDeparturePassengers(Airport *a);



#endif