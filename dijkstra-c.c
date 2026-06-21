#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define true 1
#define false 0

typedef int bool; 

typedef struct aux {
    int peso;
    int vertice;
    struct aux* prox;
} ElemLista, *PONT;

typedef struct fila{
    PONT frente; //frente da fila
    PONT fundo; 
} Fila;

typedef struct {
    int numVertices;
    int numArestas;
    int ehDirecionado;
    int ehPonderado;
    ElemLista** A; //um ponteiro para um ponteiro para um nó da lista
} Grafo;


//cria um grafo vazio com o numero de vertices escolhido
bool inicializaGrafo (Grafo *g, int vertices, int direcao, int ponderado){ 
    if (g == NULL || vertices < 1) return false; //verifica se o grafo existe
    
    //preenche os elementos da struct grafo e aloca um array para os ponteiros da lista
    
    if (direcao == 1) {
        g->ehDirecionado = false;
    }    
    else {
        if (direcao == 2) {
            g->ehDirecionado = true;
        }
        else {
            return false;
        }
    }
    
    if (ponderado == 1) {
        g->ehPonderado = false;
    }    
    else {
        if (ponderado == 2) {
            g->ehPonderado = true;
        }
        else {
            return false;
        }
    }
    
    g-> numVertices =  vertices;
    g-> numArestas = 0;
    g-> A = (ElemLista**) malloc (sizeof(ElemLista*) * vertices); 
    
    int x; 
    //preenche os vertices do grafo com valores nulos
    for (x = 0; x < vertices; x++){ 
        g-> A[x] = NULL;
    }
    return true;
}


//auxilia a função de inserir aresta
bool insereArestaAux(Grafo *g, int v1, int v2, int peso){
    ElemLista *novo, *ant = NULL; 
    ElemLista *atual = g->A[v1];
    
    //armazena a posição do vertice anterior ao v2
    while(atual && atual->vertice != v2){
        ant = atual;
        atual = atual->prox;
    }
    
    if(atual && atual->vertice == v2) return false; //caso o v2 já esteja inserido 
    novo = malloc(sizeof(ElemLista));
    novo->peso = peso;
    novo->vertice = v2;
    novo->prox = atual;
    
    if(ant) ant->prox = novo; //para inserção no fim ou no meio
    else g->A[v1] = novo; //para a primeira inserção
    return true;
}

//insere uma aresta no grafo
bool insereAresta(Grafo *g, int v1, int v2, int peso){
    //tratamento de erro
    if (!g || v1 < 0 || v2 < 0 || v1 == v2 || v1 >= g->numVertices || v2 >= g->numVertices) return false;
    
    if (insereArestaAux(g, v1, v2, peso)){
        g->numArestas++; 
        //se não for direcionado, insere indo e voltando
        if (g->ehDirecionado == false){
            insereArestaAux(g, v2, v1, peso); 
        }
    }
    return true;
}

int dijkstra(Grafo *g, int v1, int v2){
    // Validação de segurança dos parâmetros de entrada
    if (!g || v1 < 0 || v2 < 0 || v1 >= g->numVertices || v2 >= g->numVertices) {
        return -1;
    }
    
    int tam_resolvido, w, v, min_dist, custo;
    ElemLista *p;
    
    // Alocação dinâmica de memória para os vetores de controlo
    int *pred = malloc(g->numVertices * sizeof(int));
    int *dist = malloc(g->numVertices * sizeof(int));
    bool *resolvido = malloc(g->numVertices * sizeof(bool)); // Ajustado para tipo bool nativo
    
    if (pred == NULL || dist == NULL || resolvido == NULL) {
        printf("Falha na alocação de memória.\n");
        free(pred);  
        free(dist);
        free(resolvido);
        return -1;  
    }
    
    // Inicialização do estado de todos os vértices
    for (int i = 0; i < g->numVertices; i++){
        dist[i] = INT_MAX;
        pred[i] = -1;
        resolvido[i] = false;
    }
    
    // O vértice de origem tem distância zero para si mesmo
    dist[v1] = 0;
    tam_resolvido = 0;
    
    // Ciclo principal: executa até que todos os vértices acessíveis sejam explorados
    while(tam_resolvido < g->numVertices){
        min_dist = INT_MAX;
        v = -1;
        
        // Estratégia Gulosa: Seleciona o vértice não resolvido com a menor distância atual
        for (int i = 0; i < g->numVertices; i++){
            if(resolvido[i] == false && dist[i] < min_dist){
                v = i;
                min_dist = dist[i];
            }
        }
    
        // Se nenhum vértice foi encontrado ou os restantes são inacessíveis (distância infinito)
        if (v == -1 || min_dist == INT_MAX) {
            break;
        }
        
        // Marca o vértice atual como explorado/resolvido
        resolvido[v] = true; 
        tam_resolvido++;
        
        // Processo de Relaxamento: Avalia todas as arestas que saem do vértice v
        for (p = g->A[v]; p != NULL; p = p->prox){
            w = p->vertice;
            custo = p->peso;

            // Proteção contra overflow: Só relaxa se dist[v] for um caminho válido já descoberto
            if(resolvido[w] == false && dist[v] != INT_MAX && dist[w] > dist[v] + custo) { 
                dist[w] = dist[v] + custo;
                pred[w] = v;
            }
        }
    }
    
    // Armazena o resultado final antes de libertar a memória dos vetores auxiliares
    int resultado = dist[v2];
    
    // Libertação da memória alocada dinamicamente
    free(resolvido);
    free(pred);
    free(dist);
    
    // Se o vértice de destino não foi alcançado, retorna -1
    if(resultado == INT_MAX) {
        return -1;
    } else {
        return resultado;
    }
}

int main()
{
    Grafo *g = malloc(sizeof(Grafo));
    if(g == NULL){
        printf("Ocorreu um erro de alocação de memória.\n");
        return false;
    }
 
    // Inicializa o grafo com:
    // - 10 vértices 
    // - Direção = 2 (Direcionado / ehDirecionado = true)
    // - Ponderado = 2 (Possui peso / ehPonderado = true)
    inicializaGrafo(g, 10, 2, 2);

    // --- ARESTAS SAINDO DO VÉRTICE 1 ---
    // Não há setas saindo do vértice 1.

    // --- ARESTAS SAINDO DO VÉRTICE 2 ---
    insereAresta(g, 2, 7, 3);  // 2 -> 7 com peso 3
    insereAresta(g, 2, 1, 8);  // 2 -> 1 com peso 8

    // --- ARESTAS SAINDO DO VÉRTICE 3 ---
    insereAresta(g, 3, 5, 8);  // 3 -> 5 com peso 8

    // --- ARESTAS SAINDO DO VÉRTICE 4 ---
    insereAresta(g, 4, 1, 1);  // 4 -> 1 com peso 1
    insereAresta(g, 4, 8, 2);  // 4 -> 8 com peso 2

    // --- ARESTAS SAINDO DO VÉRTICE 5 ---
    insereAresta(g, 5, 1, 9);  // 5 -> 1 com peso 9
    insereAresta(g, 5, 4, 5);  // 5 -> 4 com peso 5
    insereAresta(g, 5, 6, 1);  // 5 -> 6 com peso 1

    // --- ARESTAS SAINDO DO VÉRTICE 6 ---
    insereAresta(g, 6, 3, 2);  // 6 -> 3 com peso 2
    insereAresta(g, 6, 8, 3);  // 6 -> 8 com peso 3
    insereAresta(g, 6, 9, 7);  // 6 -> 9 com peso 7

    // --- ARESTAS SAINDO DO VÉRTICE 7 ---
    insereAresta(g, 7, 3, 0);  // 7 -> 3 com peso 0
    insereAresta(g, 7, 5, 1);  // 7 -> 5 com peso 1

    // --- ARESTAS SAINDO DO VÉRTICE 8 ---
    insereAresta(g, 8, 5, 1);  // 8 -> 5 com peso 1
    insereAresta(g, 8, 9, 3);  // 8 -> 9 com peso 3


    // --- EXECUÇÃO E TESTE DO ALGORITMO DE DIJKSTRA ---
    // Exemplo: Calculando o caminho mínimo do vértice 2 até o vértice 6
    int origem = 6;   
    int destino = 1;  
    
    int custo_caminho = dijkstra(g, origem, destino);
    
    if(custo_caminho == -1) {
        printf("Nao existe caminho alcancavel do vertice %d ate o vertice %d.\n", origem, destino);
    } else {
        printf("A distancia minima do vertice %d ate o vertice %d é: %d\n", origem, destino, custo_caminho);
    }
    
    // Libera a memória do grafo alocado dinamicamente antes de encerrar
    free(g->A);
    free(g);
 
 
    return 0;
}
