#include <stdio.h>
#include <stdlib.h>

void primeiraMaiuscula(char nome[100]);

int main(void)
{
    char nome[100];

    printf("Digite seu nome completo: ");
    fgets(nome, 100, stdin);

    primeiraMaiuscula(nome);

    printf("Nome corrigido: %s", nome);

    return 0;
}


void primeiraMaiuscula(char *nome)
{
    int i;

    if (nome[0] >= 'a' && nome[0] <= 'z') {
        nome[0] = nome[0] - 32;
    }

    for (i = 0; nome[i] != '\0'; i++) {
        if (nome[i] == ' ') {
            if (nome[i + 1] >= 'a' && nome[i + 1] <= 'z') {
                nome[i + 1] = nome[i + 1] - 32;
            }
        }
    }
}