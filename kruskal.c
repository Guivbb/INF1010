#include <stdio.h>
#include <stdlib.h>

#define V 10
#define E 19

typedef struct {
    int u, v, peso;
} Aresta;

int pai[V + 1];

int find(int i) {
    while (pai[i] != i) {
        pai[i] = pai[pai[i]];
        i = pai[i];
    }
    return i;
}

void union_sets(int i, int j) {
    int raiz_i = find(i);
    int raiz_j = find(j);
    pai[raiz_i] = raiz_j;
}

int comparar(const void *a, const void *b) {
    return ((Aresta *)a)->peso - ((Aresta *)b)->peso;
}

int main() {
    Aresta arestas[E] = {
        {1, 3, 3}, {1, 5, 4}, {1, 8, 3}, {1, 9, 3}, {1, 10, 1},
        {2, 3, 4}, {2, 10, 1},
        {3, 4, 1}, {3, 6, 1}, {3, 8, 2}, {3, 9, 4}, {3, 10, 4},
        {4, 5, 2}, {4, 7, 2},
        {5, 7, 2}, {5, 8, 4},
        {6, 7, 3},
        {8, 9, 1}, {8, 10, 2}
    };

    qsort(arestas, E, sizeof(Aresta), comparar);

    for (int i = 1; i <= V; i++) {
        pai[i] = i;
    }

    int custo_total = 0;
    int arestas_aceitas = 0;

    printf("algoritmo de kruskal - arvore geradora minima\n");

    for (int i = 0; i < E && arestas_aceitas < V - 1; i++) {
        int u = arestas[i].u;
        int v = arestas[i].v;
        int peso = arestas[i].peso;

        if (find(u) != find(v)) {
            union_sets(u, v);
            custo_total += peso;
            arestas_aceitas++;
            printf("aresta (%d, %d) - peso: %d -> aceita\n", u, v, peso);
        } else {
            printf("aresta (%d, %d) - peso: %d -> rejeitada (forma ciclo)\n", u, v, peso);
        }
    }

    printf("custo total minimo: %d\n", custo_total);

    return 0;
}
