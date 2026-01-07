#include <stdio.h>
#include <string.h>
#include "utils/status.h"
#include <stdlib.h>

enum status {
    ON_TIME,
    DELAYED,
    CANCELLED
};

Status* parseStatus(char *str) {
    Status* s = malloc(sizeof(Status));
    if (!s) return NULL;

    if (strcmp(str, "On Time") == 0)      *s = ON_TIME;
    else if (strcmp(str, "Delayed") == 0) *s = DELAYED;
    else if (strcmp(str, "Cancelled") == 0) *s = CANCELLED;
    else *s = ON_TIME;

    return s;
}

int isDelayed(Status* status) {
    return status && *status == DELAYED;
}

int isCancelled(Status* status) {
    return status && *status == CANCELLED;
}

Status* setInicialStatus() {
    Status* s = malloc(sizeof(Status));
    if (!s) return NULL;

    *s = CANCELLED;
    return s;
}