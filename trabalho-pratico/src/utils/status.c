#include <stdio.h>
#include <string.h>

typedef enum status {
    ON_TIME,
    DELAYED,
    CANCELLED
} Status;

Status parseStatus(char *str) {
    if (strcmp(str, "On Time") == 0) return ON_TIME;
    if (strcmp(str, "Delayed") == 0) return DELAYED;
    if (strcmp(str, "Cancelled") == 0) return CANCELLED;
    return ON_TIME;
}
