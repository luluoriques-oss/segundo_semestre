/*
==============================================================================
 TRABALHO APLICADO EM GRAFOS - O LABIRINTO COM LAMA
 Disciplina: Estrutura de Dados
 Integrante(s): (preencher com o nome)
==============================================================================

 O QUE O PROGRAMA FAZ
   Etapa 1: caminho com MENOS PASSOS da entrada (E) ate a saida (S), pela
            BUSCA EM LARGURA.
   Etapa 2: caminho de MENOR CUSTO, pelo algoritmo de DIJKSTRA. Entrar numa
            casa de lama (~) custa 3; entrar nas demais casas livres custa 1.
   No fim, compara os dois caminhos: passos, custo e se sao o mesmo caminho.

 DECISOES E JUSTIFICATIVAS

 a) Dimensoes e labirinto
    LINHAS = 25 e COLUNAS = 71. O labirinto e o vetor de strings
    lab[LINHAS][COLUNAS + 1], escrito neste arquivo logo abaixo dos #define.
    Sao os unicos pontos que mudam quando o labirinto muda. O "+ 1" e a
    posicao do '\0', que marca o fim de cada string.

 b) Validacao do labirinto (funcao validar)
    Antes de qualquer busca o programa confere: (1) cada linha tem exatamente
    COLUNAS caracteres: o '\0' precisa estar na posicao COLUNAS e nao pode
    aparecer antes dela; (2) so existem os caracteres ' ', '~', '#', 'E' e
    'S'; (3) existe exatamente uma entrada E e exatamente uma saida S.
    Se algo falhar, o programa informa o problema e NAO executa as buscas.
    A borda de paredes nao e exigida pela validacao; mesmo assim, os limites
    da matriz sao sempre testados antes de olhar uma casa vizinha.

 c) Ordem dos vizinhos e desempate
    Os vizinhos sao examinados sempre nesta ordem: cima, direita, baixo,
    esquerda (vetores dl e dc). No Dijkstra, quando duas casas empatam na
    menor distancia, vence a de MENOR NUMERO (numero = linha * COLUNAS +
    coluna): a varredura em menor() comeca no indice 0 e so troca a casa
    escolhida quando encontra uma distancia ESTRITAMENTE menor.

 d) Modelagem e representacao do grafo
    Vertice = toda casa que nao e parede (casa livre, lama, E e S).
    Aresta  = passagem entre duas casas vizinhas (cima, baixo, esquerda,
    direita). Parede nao gera vertice nem aresta.
    Etapa 1: grafo nao direcionado e sem peso (todo passo custa 1).
    Etapa 2: grafo DIRECIONADO e ponderado. Cada passagem vira DOIS arcos,
    um em cada sentido, e o peso do arco u -> v e o custo de ENTRAR em v
    (1 ou 3). O custo depende do sentido (casa comum -> lama custa 3, lama
    -> casa comum custa 1), entao uma matriz de pesos simetrica estaria errada.
    Representacao: a propria GRADE e usada como grafo IMPLICITO. Nada e
    montado antes: os vizinhos de uma casa sao calculados na hora, a partir
    dos deslocamentos, e o peso do arco sai do caractere da casa de destino.
    Por que nao matriz nem lista de adjacencia: sao 25 x 71 = 1775 casas.
    Uma matriz de pesos teria 1775 x 1775 = 3.150.625 posicoes (como variavel
    local estouraria a pilha), quase todas vazias, porque cada casa tem no
    maximo 4 vizinhos (grafo esparso). Uma lista exigiria malloc e mais codigo
    para guardar o que a grade ja informa. A operacao que as buscas mais
    fazem e "percorrer os vizinhos de uma casa", que na grade custa 4 somas
    e 2 testes, sem memoria extra.
    Cada casa recebe o numero linha * COLUNAS + coluna, usado como indice dos
    vetores pai, dist e visitado (1775 posicoes cada; as posicoes das paredes
    existem, mas nunca sao usadas).

 e) Formato da saida
    O caminho e escrito como sequencia de casas (linha,coluna), da entrada ate
    a saida, com linha e coluna contadas a partir de 0 na matriz inteira,
    incluindo a borda. Depois vem o numero de PASSOS (casas do caminho - 1) e
    o CUSTO (soma do custo de entrada de cada casa, sem contar a casa E).
    Sem caminho, o programa escreve uma mensagem dizendo isso.

 f) Por que cada algoritmo
    Busca em largura: num grafo sem peso ela descobre cada casa pela menor
    quantidade de passos possivel (visita por camadas), entao a distancia da
    saida e o minimo. A casa e marcada ao ser DESCOBERTA (entrada na fila),
    assim cada casa entra na fila uma unica vez.
    Dijkstra: com custos diferentes o caminho com menos passos pode nao ser o
    mais barato. A cada rodada ele escolhe a casa nao definitiva de menor
    distancia (que passa a ser definitiva) e relaxa as vizinhas. Isso garante
    o menor custo porque nenhum custo e negativo. Casa que nao e alcancavel
    termina com distancia INF.
==============================================================================
*/

#include <stdio.h>
#include <stdlib.h>

#define LINHAS 25
#define COLUNAS 71
#define TOTAL (LINHAS * COLUNAS)
#define INF 99999
#define CUSTO_COMUM 1
#define CUSTO_LAMA 3

/* LABIRINTO: para trocar de labirinto, so este vetor muda */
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

/* deslocamentos: cima, direita, baixo, esquerda */
int dl[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

/* prototipos */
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