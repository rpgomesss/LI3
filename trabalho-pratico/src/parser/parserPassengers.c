#include "parser.h"
#include "managers/passengersManager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>

int verifyEmail(const char *email) {
    if (email == NULL) return 0;

    const char *arroba = strchr(email, '@');
    if (!arroba) return 0; // Sem @
    if (strchr(arroba + 1, '@')) return 0; // Avanca para a posicao seguinte ao @ e verify se existe outro

    // username = posicao do @ - email
    int userLength = arroba - email;
    if (userLength == 0) return 0;

    // verifyr username
    for (int i = 0; i < userLength; i++) {
        char c = email[i];
        if (!(islower(c) || isdigit(c) || c == '.'))
            return 0; // se nao for minuscula ou digito ou . retorna 0
        if (c == '.' && (i == 0 || i == userLength - 1 || email[i + 1] == '.'))
            return 0; // ponto no início, no fim ou seguido
    }

    // domínio = posicao a seguir ao @
    const char *domain = arroba + 1;
    const char *dot = strchr(domain, '.');
    if (!dot) return 0; // sem ponto no domínio
    if (strchr(dot + 1, '.')) return 0; // mais de um ponto

    int beforeDotLength = dot - domain; // tamanho antes do ponto
    int afterDotLength = strlen(dot + 1); // tamanho depois do ponto

    if (beforeDotLength < 1 || afterDotLength < 2 || afterDotLength > 3)
        return 0;

    // verifyr lstring (antes do ponto)
    for (int i = 0; i < beforeDotLength; i++)
        if (!islower(domain[i])) return 0;

    // verifyr rstring (depois do ponto)
    for (int i = 0; i < afterDotLength; i++)
        if (!islower(dot[1 + i])) return 0;

    return 1;
}

int verifyDocumentNumber(const char *documentNumber){
    int length = strlen(documentNumber);
    if (length != 9) return 0;
    for(int i = 0 ; i < length ; i++){
        if(!isdigit(documentNumber[i])) return 0;
        if(documentNumber[i] == ' ') return 0;
    }
    return 1;
}

int verifyGender(const char *gender){
    int length = strlen(gender);
    if(length > 1) return 0;
    if(gender[0] != 'M' && gender[0] != 'F' && gender[0] != 'O') return 0;
    return 1;
}

char *nextDateField(char **state) {
    char *actual = strtok_r(NULL, "-", state);
    if (!actual) return NULL;
    return strdup((actual));
}

int verifyDob(const char *dob){
    int i, length = strlen(dob);
    if (length != 10) return 0;
    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (dob[i] != '-') return 0;
        } else if (!isdigit(dob[i])) {
            return 0;
        }
    }
    char *buffer = strdup(dob);
    char *state = NULL;

    char *actual = strtok_r(buffer, "-", &state);

    char *year = strdup(actual);
    char *month = nextDateField(&state);
    char *day = nextDateField(&state);

    if(strlen(year) != 4 || atoi(year) > 2025) return 0;
    if (strlen(month) != 2 || atoi(month) > 12 || strcmp(month, "00") == 0) return 0;
    if (strlen(day) != 2 || atoi(day) > 31 || strcmp(day, "00") == 0) return 0;
    

    free(buffer);
    free(year);
    free(month);
    free(day);
    
    return 1;
}

void parserPassengers(char *line, PassengersManager *passengers) {
    char *buffer = strdup(line);
    char *state = NULL;

    char *actual = strtok_r(buffer, ",", &state);
    if (!actual){
        free(buffer);
        return;
    }

    char *documentNumber = strdup(removeDoubleQuotes(actual));
    char *firstName = nextSafeField(&state);
    char *lastName = nextSafeField(&state);
    char *dob = nextSafeField(&state);
    char *nationality = nextSafeField(&state);
    char *gender = nextSafeField(&state);
    char *email = nextSafeField(&state);
    char *phone = nextSafeField(&state);
    char *address = nextSafeField(&state);
    char *photo = nextSafeField(&state);

    int valid = 1;

    if (!verifyEmail(email)) valid = 0;
    if (!verifyDocumentNumber(documentNumber)) valid = 0;
    if (!verifyGender(gender)) valid = 0;
    if (!verifyDob(dob)) valid = 0;

    if (!valid) addErrorsFile("passengers_errors.csv",line);
    else{
        addPassengers(passengers, documentNumber, firstName, lastName, dob, nationality, gender);
    }

    free(documentNumber);
    free(firstName);
    free(lastName);
    free(dob);
    free(nationality);
    free(gender);
    free(email);
    free(phone);
    free(address);
    free(photo);
    free(buffer);
}

void lerCSVPassengers(const char *file, PassengersManager* passengers) {
    FILE *f = fopen(file, "r");
    if (!f) {
        perror("Erro ao abrir ficheiro");
        return;
    }

    char *line = NULL;
    size_t length = 0;

    // Ignorar cabeçalho
    getline(&line, &length, f);

    // Ler linha a linha
    while (getline(&line, &length, f) != -1) {
        line[strcspn(line, "\n")] = '\0'; // remover \n
        parserPassengers(line, passengers);
    }

    free(line);
    fclose(f);
}