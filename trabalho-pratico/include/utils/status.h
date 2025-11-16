#ifndef STATUS_H
#define STATUS_H

/**
 * @file status.h
 * @brief Defines the Status enum and functions for parsing flight statuses.
 * 
 * This module provides an enumeration of possible flight statuses and
 * a helper function to parse a string into the corresponding Status value.
 */

/**
 * @enum status
 * @brief Represents the possible statuses of a flight.
 */
typedef enum status {
    ON_TIME,    /**< Flight is on time */
    DELAYED,    /**< Flight is delayed */
    CANCELLED   /**< Flight is cancelled */
} Status;

/**
 * @brief Parses a string into a Status enum value.
 * 
 * Recognized strings (case-sensitive):
 * - "On Time" → ON_TIME
 * - "Delayed" → DELAYED
 * - "Cancelled" → CANCELLED
 * 
 * Any unrecognized string defaults to ON_TIME.
 * 
 * @param str Input string representing the status.
 * @return Corresponding Status enum value.
 */
Status parseStatus(char *str);

#endif
