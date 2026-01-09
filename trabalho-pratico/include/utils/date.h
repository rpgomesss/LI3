#ifndef DATE_H
#define DATE_H

/**
 * @file date.h
 * @brief Date abstraction and calendar utilities.
 *
 * This module provides a compact Date abstraction based on the number
 * of days elapsed since 1970-01-01. It includes parsing, comparison,
 * arithmetic operations, and utilities for week-based calculations.
 */

/**
 * @brief Opaque structure representing a calendar date.
 */
typedef struct date Date;

/**
 * @brief Parses a date string and creates a Date object.
 *
 * Expects a string in ISO format:
 * <pre>YYYY-MM-DD</pre>
 *
 * @param s Null-terminated date string.
 *
 * @return Pointer to a newly allocated Date, or NULL if parsing
 *         fails or memory allocation fails. The returned Date must
 *         be freed by the caller.
 */
Date* parse_date(char* s);

/**
 * @brief Compares two Date objects.
 *
 * @param a Pointer to the first Date.
 * @param b Pointer to the second Date.
 *
 * @return A negative value if a < b,
 *         zero if a == b,
 *         or a positive value if a > b.
 */
int date_compare(Date* a, Date* b);

/**
 * @brief Adds a number of days to a Date.
 *
 * Modifies the given Date in place.
 *
 * @param date Pointer to the Date to be modified.
 * @param n Number of days to add (may be negative).
 *
 * @return Pointer to the modified Date.
 */
Date* add_days(Date* date, int n);

/**
 * @brief Adjusts a Date to the previous Sunday.
 *
 * Modifies the given Date in place so that it represents the Sunday
 * of the same week.
 *
 * @param date Pointer to the Date to be modified.
 *
 * @return Pointer to the modified Date.
 */
Date* get_sunday(Date* date);

/**
 * @brief Computes a unique identifier for the week of a given Date.
 *
 * The week identifier corresponds to the internal day count of the
 * Sunday that starts the week of the given date.
 *
 * @param date Pointer to a Date.
 *
 * @return Week identifier, or -1 if date is NULL.
 */
int getWeekId(Date* date);

/**
 * @brief Creates a Date corresponding to a given week identifier.
 *
 * The returned Date represents the Sunday associated with the given
 * week identifier.
 *
 * @param weekId Week identifier.
 *
 * @return Pointer to a newly allocated Date representing the week.
 *         The returned Date must be freed by the caller.
 */
Date* getDateFromWeekId(int weekId);

#endif
