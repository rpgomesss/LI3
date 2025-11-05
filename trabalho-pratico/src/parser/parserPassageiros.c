#include "../../include/parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>


//tira as aspas no inicio e no fim de cada palavra
char *tiraAspas(char *s) {
    size_t len = strlen(s);
    if (s[0] == '"' && s[len - 1] == '"') {
        s[len - 1] = '\0';
        s++;
    }
    return s;
}

char *proximoCampoSeguro(char **contexto) {
    char *campo = strtok_r(NULL, ",", contexto);
    if (!campo) return NULL;

    // Se o campo começa com aspas mas não termina, junta até fechar
    if (campo[0] == '"' && campo[strlen(campo) - 1] != '"') {
        char buffer[512] = "";
        strcat(buffer, campo);

        while ((campo = strtok_r(NULL, ",", contexto))) {
            strcat(buffer, ",");
            strcat(buffer, campo);
            if (campo[strlen(campo) - 1] == '"') break;
        }

        return strdup(tiraAspas(buffer));
    }

    return strdup(tiraAspas(campo));
}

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
    for(int i = 0 ; i < len ; i++){
        if(!isdigit(documentNumber[i])) return 0;
    }
    return 1;
}

int verificaGender(const char *gender){
    int len = strlen(gender);
    if(len > 1) return 0;
    if(gender[0] != 'M' || gender[0] != 'F' || gender[0] != 'O') return 0;
    return 1;
}

void parserPassageiros(const char *linha) {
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

    if (!valido) //errorsFile(ficheiro,linha);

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
}

void lerCSV_Passageiros(const char *ficheiro) {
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
        parserPassageiros(linha);
    }

    free(linha);
    fclose(f);
}