#include <stdio.h>
#include <stdlib.h>

void ordenar3(int *a, int *b, int *c);

int main(void) {
    int a, b, c;

    printf("Digite tres inteiros: ");
    scanf("%i %i %i", &a, &b, &c);

    ordenar3(&a, &b, &c);

    printf("Valores em ordem crescente: %i %i %i\n", a, b, c);

    return 0;
}


void ordenar3(int *a, int *b, int *c) {
    int auxiliar;

    if (*a > *b) {
        auxiliar = *a;
        *a = *b;
        *b = auxiliar;
    }

    if (*a > *c) {
        auxiliar = *a;
        *a = *c;
        *c = auxiliar;
    }

    if (*b > *c) {
        auxiliar = *b;
        *b = *c;
        *c = auxiliar;
    }
}