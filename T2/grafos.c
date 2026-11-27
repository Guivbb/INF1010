#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 10
#define E 20

typedef struct {
    int u, v, peso;
} Aresta;

typedef struct no {
    int destino, peso;
    struct no *prox;
} No;

/* Questao 1 - Matriz e lista de adjacencias */
void liberarListas(No *lista[]) {
    for (int i = 1; i <= V; i++) {
        while (lista[i] != NULL) {
            No *p = lista[i];
            lista[i] = p->prox;
            free(p);
        }
    }
}

int montarListas(int mat[][V + 1], No *lista[]) {
    for (int i = 1; i <= V; i++) {
        for (int j = V; j >= 1; j--) {
            if (mat[i][j] == 0) continue;
            No *novo = malloc(sizeof(No));
            if (novo == NULL) {
                liberarListas(lista);
                return 0;
            }
            novo->destino = j;
            novo->peso = mat[i][j];
            novo->prox = lista[i];
            lista[i] = novo;
        }
    }
    return 1;
}

void imprimirGrafo(int mat[][V + 1], No *lista[]) {
    puts("MATRIZ DE ADJACENCIAS (0 = sem aresta)");
    printf("   ");
    for (int j = 1; j <= V; j++) printf("%3d", j);
    puts("");
    for (int i = 1; i <= V; i++) {
        printf("%2d ", i);
        for (int j = 1; j <= V; j++) printf("%3d", mat[i][j]);
        puts("");
    }
    puts("\nLISTA DE ADJACENCIAS (destino,peso)");
    for (int i = 1; i <= V; i++) {
        printf("%2d -> ", i);
        for (No *p = lista[i]; p != NULL; p = p->prox)
            printf("(%d,%d) -> ", p->destino, p->peso);
        puts("NULL");
    }
}

/* Questao 2 - Algoritmo de Kruskal */
int comparar(const void *a, const void *b) {
    const Aresta *x = a, *y = b;
    if (x->peso != y->peso) return x->peso - y->peso;
    if (x->u != y->u) return x->u - y->u;
    return x->v - y->v;
}

int encontrar(int pai[], int x) {
    if (pai[x] != x) pai[x] = encontrar(pai, pai[x]);
    return pai[x];
}

void kruskal(Aresta arestas[]) {
    int pai[V + 1], custo = 0, qtd = 0;
    for (int i = 1; i <= V; i++) pai[i] = i;
    qsort(arestas, E, sizeof(Aresta), comparar);
    puts("\nKRUSKAL");
    for (int i = 0; i < E && qtd < V - 1; i++) {
        Aresta a = arestas[i];
        int x = encontrar(pai, a.u);
        int y = encontrar(pai, a.v);
        printf("%d - %d (peso %d): ", a.u, a.v, a.peso);
        if (x != y) {
            pai[x] = y;
            custo += a.peso;
            qtd++;
            printf("aceita; custo acumulado = %d\n", custo);
        } else {
            puts("rejeitada (ciclo)");
        }
    }
    if (qtd != V - 1) puts("Grafo desconexo: floresta geradora minima.");
    printf("Arestas escolhidas: %d\nCusto total: %d\n", qtd, custo);
}

/* Questao 3 - Algoritmo de Dijkstra */
void imprimirCaminho(int anterior[], int v) {
    if (anterior[v] != -1) {
        imprimirCaminho(anterior, anterior[v]);
        printf(" -> ");
    }
    printf("%d", v);
}

void dijkstra(int mat[][V + 1], int origem) {
    int dist[V + 1], anterior[V + 1], visitado[V + 1] = {0};
    for (int i = 1; i <= V; i++) {
        dist[i] = INT_MAX;
        anterior[i] = -1;
    }
    dist[origem] = 0;
    printf("\nDIJKSTRA - origem %d\n", origem);
    for (int k = 0; k < V; k++) {
        int u = -1, menor = INT_MAX;
        for (int i = 1; i <= V; i++) {
            if (!visitado[i] && dist[i] < menor) {
                u = i;
                menor = dist[i];
            }
        }
        if (u == -1) break;
        visitado[u] = 1;
        printf("Vertice %d confirmado (distancia %d)\n", u, dist[u]);
        for (int v = 1; v <= V; v++) {
            int peso = mat[u][v];
            if (!visitado[v] && peso > 0 && dist[u] + peso < dist[v]) {
                dist[v] = dist[u] + peso;
                anterior[v] = u;
                printf("  Atualiza %d: distancia %d, anterior %d\n", v, dist[v], u);
            }
        }
    }
    puts("\nDestino | Distancia | Caminho");
    for (int i = 1; i <= V; i++) {
        printf("%7d | ", i);
        if (dist[i] == INT_MAX) puts("INF | Inalcancavel");
        else {
            printf("%9d | ", dist[i]);
            imprimirCaminho(anterior, i);
            puts("");
        }
    }
}

int main(void) {
    Aresta arestas[E] = {
        {1,3,3}, {1,5,4}, {1,8,3}, {1,9,3}, {1,10,1},
        {2,3,4}, {2,10,1}, {3,4,1}, {3,6,1}, {3,8,2},
        {3,9,4}, {3,10,4}, {4,5,2}, {4,7,2}, {5,7,2},
        {5,8,4}, {6,7,3}, {8,9,1}, {8,10,2}, {9,10,4}
    };
    int mat[V + 1][V + 1] = {0};
    No *lista[V + 1] = {NULL};
    /* Questao 1 */
    /* O grafo nao e direcionado, por isso a matriz e simetrica. */
    for (int i = 0; i < E; i++) {
        int u = arestas[i].u, v = arestas[i].v;
        mat[u][v] = mat[v][u] = arestas[i].peso;
    }
    if (!montarListas(mat, lista)) {
        fprintf(stderr, "Falha de alocacao.\n");
        return EXIT_FAILURE;
    }
    imprimirGrafo(mat, lista);

    /* Questao 2 */
    kruskal(arestas);

    /* Questao 3 */
    dijkstra(mat, 8);
    liberarListas(lista);
    return EXIT_SUCCESS;
}
