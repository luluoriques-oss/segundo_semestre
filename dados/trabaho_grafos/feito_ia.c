

#include <stdio.h>
#include <stdlib.h>

#define LINHAS 25
#define COLUNAS 71
#define TOTAL (LINHAS * COLUNAS)
#define INF 99999
#define CUSTO_COMUM 1
#define CUSTO_LAMA 3


char lab[LINHAS][COLUNAS + 1] = {
    "#######################################################################",
    "#E  #                 #         #       #             ~       #       #",
    "###~# ### # ### ### # # ####### ##### ### ######### ##~## ### ####### #",
    "#       # #   # #   #   #        ~~ # ~ ~ #   #  ~  #  ~#   #~  #   # #",
    "# ### ###~### # # ##### # #### ####~##### ### # ##### # ### ### # # # #",
    "#   #~#   #   # #     # #   #~    #~~ # ~   ~   #     # ~ #   # ~ #   #",
    "### #~# ### ### ##### # ### # ### ### ### # ##### ####### # #~####### #",
    "# #   # #  ~  #   #   #     #   # #     # #         #       #     #   #",
    "# # # # ##### ##### ########### # #####~##### ####### ##### # #~# # ###",
    "# # # # #   #    ~#  ~          #     #     # # #     #       #~# ~   #",
    "# # # # # # ### # #####~#### ######## ##### # # # ##### ####### ##### #",
    "#   #  ~# # ~ # # #     #           # #   # #  ~#   # #  ~# #   #  ~ ~#",
    "# ### # # ### # #~# # # ##### ####### # ### # # ### # ### # # #~# #####",
    "#   # #   #~# #~#   # # #     #   ~ # # ~   # #  ~# # ~ # # # # #     #",
    "### # ##### # # ##### # # #####~### # #~##### # # # # ### # # ##### #~#",
    "# # ~       # #~    # #~  #   ~ # #       #     # # # #   # # #   # # #",
    "# # # ####### # ###~# ##### ## ## ####### ####### # #~# ###   # # #~#~#",
    "#   #  ~~ # ~ #   # # #   # #     #     #   #   # # #       #   # # # #",
    "#~### # # # ### # ### #~# # ### # # #~# ### ### # # #### ##~#####   # #",
    "#   # # #   # # #   #   #   #~ ~# # # #   # ~ # # #   #~  # #     # # #",
    "### # # ##### # ### ######### ### # # ####### #~#~### # # # #~##### # #",
    "# #~~ # #    ~  #~  ~     #  ~#     #     #       ~ #~  # # #   #   # #",
    "# # ###   ####### ###~##### # # ###### ## # ############# # ### # #####",
    "#      ~#           #    ~  #   ~    ~   ~   ~~           #   #  ~   S#",
    "#######################################################################"
};


int dl[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

/* variaveis globais */
int tamanho(int linha);
int validar(void);
int achar(char alvo);
int livre(int l, int c);
int custo(char casa);
void resumo(void);
int largura(int origem, int destino, int pai[], int dist[]);
int menor(int dist[], int visitado[]);
int dijkstra(int origem, int destino, int pai[], int dist[]);
int montar(int pai[], int destino, int caminho[]);
int custoCaminho(int caminho[], int n);
void exibir(int caminho[], int n);
int iguais(int a[], int na, int b[], int nb);
int etapaLargura(int entrada, int saida, int caminho[]);
int etapaDijkstra(int entrada, int saida, int caminho[]);
void comparar(int c1[], int n1, int c2[], int n2);

int main(void){

    // variaveis
    int entrada, saida;
    int cam1[TOTAL], cam2[TOTAL];
    int n1, n2;

    // entrada
    printf("LABIRINTO COM LAMA - %i linhas x %i colunas\n\n", LINHAS, COLUNAS);
    if(!validar()){
        printf("\nLabirinto invalido: as buscas nao foram executadas.\n");
        return 0;
    }
    entrada = achar('E');
    saida = achar('S');

    // processamento (cada etapa executa a busca e exibe o seu resultado)
    resumo();
    printf("Entrada E: (%i,%i)   Saida S: (%i,%i)\n\n",
           entrada / COLUNAS, entrada % COLUNAS, saida / COLUNAS, saida % COLUNAS);
    n1 = etapaLargura(entrada, saida, cam1);
    printf("\n");
    n2 = etapaDijkstra(entrada, saida, cam2);
    printf("\n");

    // saida
    if(n1 > 0 && n2 > 0){
        comparar(cam1, n1, cam2, n2);
    }else{
        printf("Saida inalcancavel: a comparacao nao foi feita.\n");
    }

    return 0;
}

/* quantos caracteres a linha tem antes do '\0' (no maximo COLUNAS) */
int tamanho(int linha){

    int n;

    n = 0;
    while(n < COLUNAS && lab[linha][n] != '\0'){
        n++;
    }

    return n;
}

/* confere o labirinto; devolve 1 se e valido e 0 se tem algum problema */
int validar(void){

    // variaveis
    int l, c, n, ok, ruim, nE, nS;

    // processamento
    ok = 1;
    nE = 0;
    nS = 0;

    for(l = 0; l < LINHAS; l++){
        n = tamanho(l);
        ruim = 0;

        if(n < COLUNAS){
            printf("Linha %i: tem %i caracteres, mas deveria ter %i.\n", l, n, COLUNAS);
            ok = 0;
        }else if(lab[l][COLUNAS] != '\0'){
            printf("Linha %i: tem mais de %i caracteres.\n", l, COLUNAS);
            ok = 0;
        }

        for(c = 0; c < n; c++){
            if(lab[l][c] == 'E'){
                nE++;
            }else if(lab[l][c] == 'S'){
                nS++;
            }else if(lab[l][c] != ' ' && lab[l][c] != '~' && lab[l][c] != '#'){
                /* so avisa o primeiro caractere invalido de cada linha */
                if(ruim == 0){
                    printf("Linha %i, coluna %i: caractere invalido '%c' (codigo %i).\n",
                           l, c, lab[l][c], (int) lab[l][c]);
                    ruim = 1;
                }
                ok = 0;
            }
        }
    }

    if(nE != 1){
        printf("O labirinto tem %i entradas (E), mas deveria ter exatamente 1.\n", nE);
        ok = 0;
    }
    if(nS != 1){
        printf("O labirinto tem %i saidas (S), mas deveria ter exatamente 1.\n", nS);
        ok = 0;
    }

    return ok;
}

/* numero da casa que tem o caractere alvo, ou -1 se nao existir */
int achar(char alvo){

    int l, c;

    for(l = 0; l < LINHAS; l++){
        for(c = 0; c < COLUNAS; c++){
            if(lab[l][c] == alvo){
                return l * COLUNAS + c;
            }
        }
    }

    return -1;
}

/* 1 se (l,c) e uma casa por onde se pode passar; 0 se fora da grade ou parede */
int livre(int l, int c){

    /* primeiro os limites, depois o conteudo da casa */
    if(l < 0 || l >= LINHAS || c < 0 || c >= COLUNAS){
        return 0;
    }

    return lab[l][c] != '#';
}

/* custo de ENTRAR numa casa (a parede nunca chega aqui) */
int custo(char casa){

    if(casa == '~'){
        return CUSTO_LAMA;
    }

    return CUSTO_COMUM;
}

/* conta vertices e arestas do grafo do labirinto */
void resumo(void){

    int l, c, v, a;

    v = 0;
    a = 0;

    for(l = 0; l < LINHAS; l++){
        for(c = 0; c < COLUNAS; c++){
            if(livre(l, c)){
                v++;
                /* so olha direita e baixo, para contar cada passagem uma vez */
                if(livre(l, c + 1)){
                    a++;
                }
                if(livre(l + 1, c)){
                    a++;
                }
            }
        }
    }

    printf("Grafo: %i vertices e %i arestas (na etapa 2 sao %i arcos).\n", v, a, 2 * a);
}

/* busca em largura; devolve quantas casas foram processadas */
int largura(int origem, int destino, int pai[], int dist[]){

    // variaveis
    int fila[TOTAL];
    int inicio, fim;
    int i, d, atual, l, c, nl, nc, viz, processadas;

    // entrada
    for(i = 0; i < TOTAL; i++){
        pai[i] = -1;
        dist[i] = -1;    /* -1 = casa ainda nao descoberta */
    }
    inicio = 0;
    fim = 0;
    processadas = 0;

    dist[origem] = 0;
    fila[fim] = origem;
    fim++;

    // processamento
    while(inicio < fim){
        atual = fila[inicio];
        inicio++;
        processadas++;

        /* a distancia da saida ja e a menor possivel: pode parar */
        if(atual == destino){
            break;
        }

        l = atual / COLUNAS;
        c = atual % COLUNAS;

        for(d = 0; d < 4; d++){
            nl = l + dl[d];
            nc = c + dc[d];

            if(livre(nl, nc)){
                viz = nl * COLUNAS + nc;

                /* marca na DESCOBERTA: entra na fila uma unica vez */
                if(dist[viz] == -1){
                    dist[viz] = dist[atual] + 1;
                    pai[viz] = atual;
                    fila[fim] = viz;
                    fim++;
                }
            }
        }
    }

    // saida
    return processadas;
}

/* casa nao definitiva de menor distancia; -1 se nenhuma e alcancavel */
int menor(int dist[], int visitado[]){

    int i, melhor, indice;

    melhor = INF;
    indice = -1;

    /* o "<" estrito deixa a casa de menor numero vencer os empates */
    for(i = 0; i < TOTAL; i++){
        if(visitado[i] == 0 && dist[i] < melhor){
            melhor = dist[i];
            indice = i;
        }
    }

    return indice;
}

/* algoritmo de Dijkstra; devolve quantas casas foram processadas */
int dijkstra(int origem, int destino, int pai[], int dist[]){

    // variaveis
    int visitado[TOTAL];
    int i, d, u, l, c, nl, nc, viz, peso, processadas;

    // entrada
    for(i = 0; i < TOTAL; i++){
        pai[i] = -1;
        dist[i] = INF;   /* INF = ainda sem caminho conhecido */
        visitado[i] = 0;
    }
    dist[origem] = 0;
    processadas = 0;

    // processamento
    for(i = 0; i < TOTAL; i++){
        u = menor(dist, visitado);

        /* o que sobrou nao e alcancavel a partir da entrada */
        if(u == -1){
            break;
        }

        visitado[u] = 1;    /* a distancia de u passa a ser definitiva */
        processadas++;

        /* a saida foi escolhida: o custo dela ja e o menor possivel */
        if(u == destino){
            break;
        }

        l = u / COLUNAS;
        c = u % COLUNAS;

        /* relaxamento dos arcos que saem de u */
        for(d = 0; d < 4; d++){
            nl = l + dl[d];
            nc = c + dc[d];

            if(livre(nl, nc)){
                viz = nl * COLUNAS + nc;

                if(visitado[viz] == 0){
                    peso = custo(lab[nl][nc]);    /* custo de entrar em viz */

                    if(dist[u] + peso < dist[viz]){
                        dist[viz] = dist[u] + peso;
                        pai[viz] = u;
                    }
                }
            }
        }
    }

    // saida
    return processadas;
}

/* segue os pais do destino ate a origem; grava o caminho na ordem correta */
int montar(int pai[], int destino, int caminho[]){

    int n, i, atual, troca;

    n = 0;
    atual = destino;
    while(atual != -1){
        caminho[n] = atual;
        n++;
        atual = pai[atual];
    }

    /* os pais levam do destino a origem: inverte para origem -> destino */
    for(i = 0; i < n / 2; i++){
        troca = caminho[i];
        caminho[i] = caminho[n - 1 - i];
        caminho[n - 1 - i] = troca;
    }

    return n;
}

/* soma o custo de entrada de cada casa, sem contar a casa E (posicao 0) */
int custoCaminho(int caminho[], int n){

    int i, soma;

    soma = 0;
    for(i = 1; i < n; i++){
        soma = soma + custo(lab[caminho[i] / COLUNAS][caminho[i] % COLUNAS]);
    }

    return soma;
}

/* escreve o caminho como sequencia de casas (linha,coluna) */
void exibir(int caminho[], int n){

    int i;

    for(i = 0; i < n; i++){
        if(i % 8 == 0){
            printf("  ");
        }
        printf("(%i,%i)", caminho[i] / COLUNAS, caminho[i] % COLUNAS);

        if(i < n - 1){
            if((i + 1) % 8 == 0){
                printf(" ->\n");
            }else{
                printf(" -> ");
            }
        }
    }
    printf("\n");
}

/* 1 se os dois caminhos sao a mesma sequencia de casas */
int iguais(int a[], int na, int b[], int nb){

    int i;

    if(na != nb){
        return 0;
    }

    for(i = 0; i < na; i++){
        if(a[i] != b[i]){
            return 0;
        }
    }

    return 1;
}

/* etapa 1: busca em largura; devolve o tamanho do caminho (0 = sem caminho) */
int etapaLargura(int entrada, int saida, int caminho[]){

    // variaveis
    int pai[TOTAL], dist[TOTAL];
    int processadas, n;

    // processamento
    processadas = largura(entrada, saida, pai, dist);

    // saida
    printf("=== ETAPA 1: busca em largura (menos passos) ===\n");
    printf("Casas processadas: %i\n", processadas);

    if(dist[saida] == -1){
        printf("Nao existe caminho da entrada ate a saida.\n");
        return 0;
    }

    n = montar(pai, saida, caminho);
    printf("Caminho:\n");
    exibir(caminho, n);
    printf("Passos: %i\n", n - 1);
    printf("Custo (somando a lama): %i\n", custoCaminho(caminho, n));

    return n;
}

/* etapa 2: Dijkstra; devolve o tamanho do caminho (0 = sem caminho) */
int etapaDijkstra(int entrada, int saida, int caminho[]){

    // variaveis
    int pai[TOTAL], dist[TOTAL];
    int processadas, n;

    // processamento
    processadas = dijkstra(entrada, saida, pai, dist);

    // saida
    printf("=== ETAPA 2: Dijkstra (menor custo) ===\n");
    printf("Casas processadas: %i\n", processadas);

    /* casa nao alcancavel termina com distancia INF: nao ha caminho a exibir */
    if(dist[saida] == INF){
        printf("Nao existe caminho da entrada ate a saida.\n");
        return 0;
    }

    n = montar(pai, saida, caminho);
    printf("Caminho:\n");
    exibir(caminho, n);
    printf("Passos: %i\n", n - 1);
    printf("Custo total: %i\n", dist[saida]);

    return n;
}

/* compara os dois caminhos encontrados */
void comparar(int c1[], int n1, int c2[], int n2){

    int custo1, custo2;

    custo1 = custoCaminho(c1, n1);
    custo2 = custoCaminho(c2, n2);

    printf("=== COMPARACAO ===\n");
    printf("Largura : %i passos, custo %i\n", n1 - 1, custo1);
    printf("Dijkstra: %i passos, custo %i\n", n2 - 1, custo2);

    if(iguais(c1, n1, c2, n2)){
        printf("Os dois caminhos sao o mesmo.\n");
    }else if(custo1 == custo2){
        printf("Caminhos diferentes com o mesmo custo.\n");
    }else if(custo1 > custo2){
        printf("Caminhos diferentes: o de menos passos custa mais.\n");
    }else{
        printf("ERRO: o Dijkstra nunca pode custar mais que a largura.\n");
    }
}