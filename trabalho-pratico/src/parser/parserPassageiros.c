#include "../../include/parser.h"
#include "../../include/gestores/gestorPassageiros.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>

int verificaEmail(const char *email) {
    if (email == NULL) return 0;

    const char *arroba = strchr(email, '@');
    if (!arroba) return 0; // Sem @
    if (strchr(arroba + 1, '@')) return 0; // Avanca para a posicao seguinte ao @ e verifica se existe outro

    // username = posicao do @ - email
    int userLen = arroba - email;
    if (userLen == 0) return 0;

    // Verificar username
    for (int i = 0; i < userLen; i++) {
        char c = email[i];
        if (!(islower(c) || isdigit(c) || c == '.'))
            return 0; // se nao for minuscula ou digito ou . retorna 0
        if (c == '.' && (i == 0 || i == userLen - 1 || email[i + 1] == '.'))
            return 0; // ponto no início, no fim ou seguido
    }

    // domínio = posicao a seguir ao @
    const char *dominio = arroba + 1;
    const char *ponto = strchr(dominio, '.');
    if (!ponto) return 0; // sem ponto no domínio
    if (strchr(ponto + 1, '.')) return 0; // mais de um ponto

    int lLen = ponto - dominio; // tamanho antes do ponto
    int rLen = strlen(ponto + 1); // tamanho depois do ponto

    if (lLen < 1 || rLen < 2 || rLen > 3)
        return 0;

    // verificar lstring (antes do ponto)
    for (int i = 0; i < lLen; i++)
        if (!islower(dominio[i])) return 0;

    // verificar rstring (depois do ponto)
    for (int i = 0; i < rLen; i++)
        if (!islower(ponto[1 + i])) return 0;

    return 1;
}

int verificaDocumentNumber(const char *documentNumber){
    int len = strlen(documentNumber);
    if (len != 9) return 0;
    for(int i = 0 ; i < len ; i++){
        if(!isdigit(documentNumber[i])) return 0;
        if(documentNumber[i] == ' ') return 0;
    }
    return 1;
}

int verificaGender(const char *gender){
    int len = strlen(gender);
    if(len > 1) return 0;
    if(gender[0] != 'M' && gender[0] != 'F' && gender[0] != 'O') return 0;
    return 1;
}

char *proximoCampoData(char **saveptr) {
    char *atual = strtok_r(NULL, "-", saveptr);
    if (!atual) return NULL;
    return strdup((atual));
}

int verificaDob(const char *dob){
    int i, len = strlen(dob);
    if (len != 10) return 0;
    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (dob[i] != '-') return 0;
        } else if (!isdigit(dob[i])) {
            return 0;
        }
    }
    char *dup = strdup(dob);
    char *contexto = NULL;

    char *token = strtok_r(dup, "-", &contexto);

    char *ano = strdup(token);
    char *mes = proximoCampoData(&contexto);
    char *dia = proximoCampoData(&contexto);

    if(strlen(ano) != 4 || atoi(ano) > 2025) return 0;
    if(strlen(mes) != 2 || atoi(mes) > 12 || mes == "00") return 0;
    if(strlen(dia) != 2 || atoi(dia) > 31 || dia == "00") return 0;

    free(dup);
    free(ano);
    free(mes);
    free(dia);
    
    return 1;
}

void parserPassageiros(const char *linha, GHashTable *passageiros) {
    char *dup = strdup(linha);
    char *contexto = NULL;

    char *token = strtok_r(dup, ",", &contexto);
    if (!token) { free(dup); return; }

    char *documentNumber = strdup(tiraAspas(token));
    char *firstName = proximoCampoSeguro(&contexto);
    char *lastName = proximoCampoSeguro(&contexto);
    char *dob = proximoCampoSeguro(&contexto);
    char *nationality = proximoCampoSeguro(&contexto);
    char *gender = proximoCampoSeguro(&contexto);
    char *email = proximoCampoSeguro(&contexto);
    char *phone = proximoCampoSeguro(&contexto);
    char *address = proximoCampoSeguro(&contexto);
    char *photo = proximoCampoSeguro(&contexto);

    int valido = 1;

    if (!verificaEmail(email)) valido = 0;
    if (!verificaDocumentNumber(documentNumber)) valido = 0;
    if (!verificaGender(gender)) valido = 0;
    if (!verificaDob(dob)) valido = 0;

    if (!valido) addErrorsFile("passengers_errors.csv",linha);
    else{
        adicionaPassageiro(passageiros, documentNumber);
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
    free(dup);
}

void lerCSV_Passageiros(const char *ficheiro, GHashTable *passageiros) {
    FILE *f = fopen(ficheiro, "r");
    if (!f) {
        perror("Erro ao abrir ficheiro");
        return;
    }

    char *linha = NULL;
    size_t len = 0;

    // Ignorar cabeçalho
    getline(&linha, &len, f);

    // Ler linha a linha
    while (getline(&linha, &len, f) != -1) {
        linha[strcspn(linha, "\n")] = '\0'; // remover \n
        parserPassageiros(linha, passageiros);
    }

    free(linha);
    fclose(f);
}