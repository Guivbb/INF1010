#include <stdio.h>
#include <limits.h>

#define V 10
#define INF INT_MAX

void imprimir_caminho(int anterior[], int j) {
    if (anterior[j] == -1) {
        printf("%d", j);
        return;
    }
    imprimir_caminho(anterior, anterior[j]);
    printf(" -> %d", j);
}

int main() {
    int grafo[V + 1][V + 1] = {0};

    int arestas[][3] = {
        {1, 3, 3}, {1, 5, 4}, {1, 8, 3}, {1, 9, 3}, {1, 10, 1},
        {2, 3, 4}, {2, 10, 1},
        {3, 4, 1}, {3, 6, 1}, {3, 8, 2}, {3, 9, 4}, {3, 10, 4},
        {4, 5, 2}, {4, 7, 2},
        {5, 7, 2}, {5, 8, 4},
        {6, 7, 3},
        {8, 9, 1}, {8, 10, 2}
    };

    int num_arestas = sizeof(arestas) / sizeof(arestas[0]);

    for (int i = 0; i < num_arestas; i++) {
        int u = arestas[i][0];
        int v = arestas[i][1];
        int peso = arestas[i][2];
        grafo[u][v] = peso;
        grafo[v][u] = peso;
    }

    int origem = 8;
    int dist[V + 1];
    int visitado[V + 1];
    int anterior[V + 1];

    for (int i = 1; i <= V; i++) {
        dist[i] = INF;
        visitado[i] = 0;
        anterior[i] = -1;
    }

    dist[origem] = 0;

    printf("algoritmo de dijkstra (origem: %d)\n", origem);

    for (int count = 1; count <= V; count++) {
        int min = INF, u = -1;

        for (int v = 1; v <= V; v++) {
            if (!visitado[v] && dist[v] < min) {
                min = dist[v];
                u = v;
            }
        }

        if (u == -1) break;
        visitado[u] = 1;

        printf("visitando no %d (distancia atual: %d)\n", u, dist[u]);

        for (int v = 1; v <= V; v++) {
            if (!visitado[v] && grafo[u][v] > 0 && dist[u] != INF && dist[u] + grafo[u][v] < dist[v]) {
                dist[v] = dist[u] + grafo[u][v];
                anterior[v] = u;
                printf("  atualiza no %d -> nova distancia: %d (via %d)\n", v, dist[v], u);
            }
        }
    }

    printf("\nresultado final:\n");
    for (int i = 1; i <= V; i++) {
        printf("no %d: distancia = %d | caminho: ", i, dist[i]);
        imprimir_caminho(anterior, i);
        printf("\n");
    }

    return 0;
}
