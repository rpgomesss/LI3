#ifndef QUERIES_H
#define QUERIES_H

#include "managers/flightsManager.h"
#include "managers/passengersManager.h"
#include "managers/airportsManager.h"
#include "managers/aircraftsManager.h"

typedef struct queryresult1 QueryResult1;
typedef struct queryresult2 QueryResult2;
typedef struct queryresult3 QueryResult3;
typedef struct queryresult4 QueryResult4;
typedef struct queryresult5line QueryResult5Line;
typedef struct queryresult5 QueryResult5;
typedef struct queryresult6 QueryResult6;

/**
 * @brief Formats the result of query1 into a string.
 * @param q1 Pointer to QueryResult1.
 * @param output Buffer to store formatted string.
 * @param size Size of the output buffer.
 * @param separator Character to separate fields in the output.
 */
void formatQuery1(QueryResult1* q1, char* output, int size, char separator);

/**
 * @brief Frees the memory used by QueryResult1.
 * @param q1 Pointer to QueryResult1 to free.
 */
void freeQueryResult1(QueryResult1 *q1);

/**
 * @brief Formats the results of query2 into a string.
 * @param q2 Array of pointers to QueryResult2.
 * @param N Number of elements in the array.
 * @param output Buffer to store formatted string.
 * @param size Size of the output buffer.
 * @param separator Character to separate fields in the output.
 */
void formatQuery2(QueryResult2** q2, int N, char* output, int size, char separator);

/**
 * @brief Frees the memory used by QueryResult2 array.
 * @param q2 Array of pointers to QueryResult2 to free.
 * @param N Number of elements in the array.
 */
void freeQueryResult2(QueryResult2** q2, int N);

/**
 * @brief Formats the result of query3 into a string.
 * @param q3 Pointer to QueryResult3.
 * @param output Buffer to store formatted string.
 * @param size Size of the output buffer.
 * @param separator Character to separate fields in the output.
 */
void formatQuery3(QueryResult3* q3, char* output, int size, char separator);

/**
 * @brief Frees the memory used by QueryResult3.
 * @param q3 Pointer to QueryResult3 to free.
 */
void freeQueryResult3(QueryResult3* q3);

/**
 * @brief Formats the result of query4 into a string.
 * @param q4 Pointer to QueryResult4.
 * @param output Buffer to store formatted string.
 * @param size Size of the output buffer.
 * @param separator Character to separate fields in the output.
 */
void formatQuery4(QueryResult4* q4, char* output, int size, char separator);

/**
 * @brief Frees the memory used by QueryResult4.
 * @param q4 Pointer to QueryResult4 to free.
 */
void freeQueryResult4(QueryResult4* q4);

/**
 * @brief Formats the result of query5 into a string.
 * @param q5 Pointer to QueryResult5.
 * @param output Buffer to store formatted string.
 * @param size Size of the output buffer.
 * @param separator Character to separate fields in the output.
 */
void formatQuery5(QueryResult5* q5, char* output, int size, char separator);

/**
 * @brief Frees the memory used by QueryResult5.
 * @param q5 Pointer to QueryResult5 to free.
 */
void freeQueryResult5(QueryResult5* q5);

/**
 * @brief Formats the result of query6 into a string.
 * @param q6 Pointer to QueryResult6.
 * @param output Buffer to store formatted string.
 * @param size Size of the output buffer.
 * @param separator Character to separate fields in the output.
 */
void formatQuery6(QueryResult6* q6, char* output, int size, char separator);

/**
 * @brief Frees the memory used by QueryResult6.
 * @param q6 Pointer to QueryResult6 to free.
 */
void freeQueryResult6(QueryResult6* q6);

/**
 * @brief Retrieves a summary of an airport by its identifier.
 * @param code Airport code.
 * @param t Pointer to AirportsManager.
 * @return Pointer to QueryResult1 with the result.
 */
QueryResult1* query1(char *code, AirportsManager *t);

/**
 * @brief Retrieves the top N aircraft with the most flights.
 * @param am Pointer to AircraftsManager.
 * @param N Number of top aircraft to retrieve.
 * @param manufacturerFilter Filter string for manufacturer.
 * @return Array of pointers to QueryResult2.
 */
QueryResult2 **query2(AircraftsManager *am, int N, char *manufacturerFilter);

/**
 * @brief Retrieves the airport with the most departures between two dates.
 * @param airports Pointer to AirportsManager.
 * @param flights Pointer to FlightsManager.
 * @param begin_date Start date string.
 * @param end_date End date string.
 * @return Pointer to QueryResult3 with the result.
 */
QueryResult3* query3(AirportsManager* airports, FlightsManager* flights, char* begin_date, char* end_date);

/**
 * @brief Retrieves the passenger who spent the most time in the top 10 spenders during a period.
 * @param passengers Pointer to PassengersManager.
 * @param begin_date Start date string.
 * @param end_date End date string.
 * @return Pointer to QueryResult4 with the result.
 */
QueryResult4* query4(PassengersManager* passengers, char* begin_date, char* end_date);

/**
 * @brief Retrieves the top N airlines with the highest average delay per flight.
 * @param m Pointer to FlightsManager.
 * @param N Number of top airlines to retrieve.
 * @return Pointer to QueryResult5 with the result.
 */
QueryResult5* query5(FlightsManager *m, int N);

/**
 * @brief Retrieves the most common destination airport for passengers of a given nationality.
 * @param p Pointer to PassengersManager.
 * @param nationality Nationality string filter.
 * @return Pointer to QueryResult6 with the result.
 */
QueryResult6 *query6(PassengersManager *p, char *nationality);



#endif
