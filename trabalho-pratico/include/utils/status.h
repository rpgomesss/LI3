#ifndef STATUS_H
#define STATUS_H

/**
 * @file status.h
 * @brief Flight status abstraction.
 *
 * This module defines the Status type used to represent the current
 * operational state of a flight, as well as utility functions to
 * create, inspect, and interpret flight statuses.
 */

/**
 * @brief Enumeration representing a flight status.
 *
 * Possible values:
 * - ON_TIME: Flight is operating on schedule.
 * - DELAYED: Flight is delayed.
 * - CANCELLED: Flight has been cancelled.
 */
typedef enum status Status;

/**
 * @brief Parses a textual representation of a flight status.
 *
 * Allocates and returns a new Status corresponding to the given string.
 * Recognized values are:
 * - "On Time"
 * - "Delayed"
 * - "Cancelled"
 *
 * Any unrecognized string defaults to ON_TIME.
 *
 * @param str Null-terminated string representing the status.
 *
 * @return Pointer to a newly allocated Status, or NULL if allocation fails.
 *         The returned Status must be freed by the caller.
 */
Status* parseStatus(char *str);

/**
 * @brief Creates and initializes a Status with the default value.
 *
 * The default initial status is CANCELLED.
 *
 * @return Pointer to a newly allocated Status initialized to CANCELLED,
 *         or NULL if allocation fails. The returned Status must be freed
 *         by the caller.
 */
Status* setInicialStatus();

/**
 * @brief Checks whether a flight status represents a delayed flight.
 *
 * @param status Pointer to a Status.
 *
 * @return 1 if the status is DELAYED, 0 otherwise.
 */
int isDelayed(Status* status);

/**
 * @brief Checks whether a flight status represents a cancelled flight.
 *
 * @param status Pointer to a Status.
 *
 * @return 1 if the status is CANCELLED, 0 otherwise.
 */
int isCancelled(Status* status);

#endif
