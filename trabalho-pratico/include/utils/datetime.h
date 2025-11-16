#ifndef DATETIME_H
#define DATETIME_H

#include <stdio.h>
#include <stdlib.h>

/**
 * @file datetime.h
 * @brief Provides the Datetime type and functions for parsing, comparing, and formatting dates.
 * 
 * This module defines the Datetime structure and functions for converting between strings and
 * Datetime objects, validating dates, and comparing them.
 */

/**
 * @struct datetime
 * @brief Represents a date and time.
 */
typedef struct datetime {
    int year;   /**< Year (e.g., 2025) */
    int month;  /**< Month (1-12) */
    int day;    /**< Day (1-31) */
    int hour;   /**< Hour (0-23) */
    int minute; /**< Minute (0-59) */
} Datetime;

/**
 * @brief Converts a Datetime object to a formatted string.
 * 
 * The returned string is in the format "YYYY-MM-DD HH:MM".
 * 
 * @param date Datetime object to convert.
 * @return Newly allocated string representing the date. Must be freed by the caller.
 */
char* datetimeToString(Datetime date);

/**
 * @brief Converts a formatted string to a Datetime object.
 * 
 * The input string must be in the format "YYYY-MM-DD HH:MM".
 * 
 * @param date String representing the date.
 * @return Datetime object parsed from the string.
 */
Datetime stringToDatetime(char* date);

/**
 * @brief Compares two dates, ignoring time.
 * 
 * @param a First Datetime object.
 * @param b Second Datetime object.
 * @return Negative if a < b, 0 if equal, positive if a > b.
 */
int compareDates(Datetime a, Datetime b);

/**
 * @brief Parses a string into a Datetime object.
 * 
 * Similar to stringToDatetime, expects format "YYYY-MM-DD HH:MM".
 * 
 * @param str String representing the date.
 * @return Datetime object parsed from the string.
 */
Datetime parseDatetime(char *str);

/**
 * @brief Verifies if a date string is valid.
 * 
 * Checks year, month, day, hour, and minute ranges. Limits dates up to 30 September 2025.
 * 
 * @param data String representing the date in format "YYYY-MM-DD HH:MM".
 * @return 1 if valid, 0 otherwise.
 */
int verifyDate(char *data);

/**
 * @brief Determines if the first date is earlier than the second.
 * 
 * @param d1 First date string ("YYYY-MM-DD HH:MM").
 * @param d2 Second date string ("YYYY-MM-DD HH:MM").
 * @return 1 if d1 is earlier than d2, 0 otherwise.
 */
int previousDate(char *d1, char *d2);

#endif
