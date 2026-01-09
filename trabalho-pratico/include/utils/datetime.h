#ifndef DATETIME_H
#define DATETIME_H

/**
 * @file datetime.h
 * @brief Date and time utilities.
 *
 * This module defines the Datetime structure and provides utility
 * functions for parsing, validating, comparing, converting, and
 * manipulating date and time values used throughout the project.
 */

/**
 * @brief Structure representing a date and time.
 *
 * The Datetime structure stores calendar date and time information
 * with minute precision.
 */
typedef struct datetime Datetime;

/**
 * @brief Converts a Datetime structure to a formatted string.
 *
 * The returned string is formatted as:
 * <pre>YYYY-MM-DD HH:MM</pre>
 *
 * The returned string is dynamically allocated and must be freed
 * by the caller.
 *
 * @param date Pointer to a Datetime structure.
 *
 * @return Newly allocated string representing the datetime,
 *         or NULL if allocation fails.
 */
char* datetimeToString(Datetime* date);

/**
 * @brief Converts a formatted datetime string to a Datetime value.
 *
 * Expects a string in the format:
 * <pre>YYYY-MM-DD HH:MM</pre>
 *
 * @param date Null-terminated string representing a datetime.
 *
 * @return Datetime structure parsed from the string.
 */
Datetime stringToDatetime(char* date);

/**
 * @brief Parses a formatted datetime string and allocates a Datetime.
 *
 * Expects a string in the format:
 * <pre>YYYY-MM-DD HH:MM</pre>
 *
 * At least the date part (YYYY-MM-DD) must be present.
 *
 * @param str Null-terminated datetime string.
 *
 * @return Pointer to a newly allocated Datetime, or NULL if parsing
 *         fails or memory allocation fails. The returned Datetime
 *         must be freed by the caller.
 */
Datetime* parseDatetime(char* str);

/**
 * @brief Validates a datetime string.
 *
 * Checks whether a given datetime string is syntactically valid and
 * within the accepted bounds (years up to 2025-09-30).
 *
 * Accepted format:
 * <pre>YYYY-MM-DD HH:MM</pre>
 *
 * @param data Null-terminated datetime string.
 *
 * @return 1 if the date is valid, 0 otherwise.
 */
int verifyDate(char* data);

/**
 * @brief Compares two Datetime values by date (ignores time).
 *
 * Compares year, month, and day fields only.
 *
 * @param a First Datetime value.
 * @param b Second Datetime value.
 *
 * @return A negative value if a < b,
 *         zero if a == b,
 *         or a positive value if a > b.
 */
int compareDates(Datetime a, Datetime b);

/**
 * @brief Determines whether one datetime precedes another.
 *
 * Compares full date and time precision.
 *
 * @param d1 First datetime string.
 * @param d2 Second datetime string.
 *
 * @return 1 if d1 represents an earlier datetime than d2,
 *         0 otherwise.
 */
int previousDate(char* d1, char* d2);

/**
 * @brief Calculates the delay in minutes between two datetimes.
 *
 * Computes the difference in minutes between the planned and the
 * actual datetime. If the actual datetime is earlier than or equal
 * to the planned one, the delay is considered zero.
 *
 * @param planned Pointer to the planned Datetime.
 * @param actual Pointer to the actual Datetime.
 *
 * @return Delay in minutes (non-negative integer).
 */
int calculateDelayMinutes(Datetime* planned, Datetime* actual);

/**
 * @brief Converts a Datetime to an integer date representation.
 *
 * The returned value follows the format:
 * <pre>YYYYMMDD</pre>
 *
 * @param dt Pointer to a Datetime structure.
 *
 * @return Integer representation of the date, or 0 if dt is NULL.
 */
int date_to_int(const Datetime* dt);

/**
 * @brief Frees a dynamically allocated Datetime.
 *
 * @param dt Pointer to the Datetime to be freed.
 */
void destroyDatetime(Datetime* dt);

#endif
