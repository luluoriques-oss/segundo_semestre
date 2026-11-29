#include <stdio.h>
#include <stdlib.h>

void fatorial(int n, float *fat);

int main(void)
{
    int n;
    float fat;

    printf("Digite um inteiro positivo: ");
    scanf("%i", &n);

    if (n >= 0) {
        fatorial(n, &fat);
        printf("%i! = %.0f\n", n, fat);
    } else {
        printf("Erro: n deve ser maior ou igual a 0.\n");
    }

    return 0;
}

void fatorial(int n, float *fat)
{
    int i;

    *fat = 1.0f;

    for (i = 1; i <= n; i++) {
        *fat *= i;
    }
}
