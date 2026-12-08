#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define V 4
#define INF 1000000000

typedef struct {
    int u, v, w;
} Edge;

static const char *NODE_NAMES[V] = {"A", "B", "C", "D"};

/* Görseldeki ağırlıklı yönsüz graf matrisi */
static const int GRAPH[V][V] = {
    /*     A    B    C    D */
    /*A*/ {0,   4,   3,   7},
    /*B*/ {4,   0,   2,   6},
    /*C*/ {3,   2,   0,   5},
    /*D*/ {7,   6,   5,   0}
};

/* ---------------- SORU 1: PRIM ---------------- */
void primMST(const int graph[V][V], int start) {
    bool inMST[V] = {false};
    int totalCost = 0;
    int edgesAdded = 0;

    inMST[start] = true;

    printf("\n=== SORU 1: PRIM ALGORITMASI (Baslangic: %s) ===\n", NODE_NAMES[start]);
    while (edgesAdded < V - 1) {
        int minW = INF;
        int uSel = -1, vSel = -1;

        for (int u = 0; u < V; u++) {
            if (inMST[u]) {
                for (int v = 0; v < V; v++) {
                    if (!inMST[v] && graph[u][v] > 0 && graph[u][v] < minW) {
                        minW = graph[u][v];
                        uSel = u;
                        vSel = v;
                    }
                }
            }
        }

        if (uSel != -1 && vSel != -1) {
            inMST[vSel] = true;
            totalCost += minW;
            edgesAdded++;
            printf("Adim %d: Secilen kenar (%s - %s), agirlik: %d | Toplam maliyet: %d\n",
                   edgesAdded, NODE_NAMES[uSel], NODE_NAMES[vSel], minW, totalCost);
        } else {
            break;
        }
    }
    printf("Prim MST Toplam Maliyeti: %d\n", totalCost);
}

/* ---------------- SORU 2: KRUSKAL ---------------- */
static int findParent(int parent[], int i) {
    while (parent[i] != i) {
        parent[i] = parent[parent[i]];
        i = parent[i];
    }
    return i;
}

static void unionSets(int parent[], int rank[], int x, int y) {
    int rx = findParent(parent, x);
    int ry = findParent(parent, y);
    if (rx == ry) return;

    if (rank[rx] < rank[ry]) {
        parent[rx] = ry;
    } else if (rank[rx] > rank[ry]) {
        parent[ry] = rx;
    } else {
        parent[ry] = rx;
        rank[rx]++;
    }
}

static int cmpEdges(const void *a, const void *b) {
    const Edge *ea = (const Edge *)a;
    const Edge *eb = (const Edge *)b;
    if (ea->w != eb->w) return ea->w - eb->w;
    if (ea->u != eb->u) return ea->u - eb->u;
    return ea->v - eb->v;
}

void kruskalMST(const int graph[V][V]) {
    Edge edges[V * V];
    int edgeCount = 0;

    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (graph[i][j] > 0) {
                edges[edgeCount].u = i;
                edges[edgeCount].v = j;
                edges[edgeCount].w = graph[i][j];
                edgeCount++;
            }
        }
    }

    qsort(edges, edgeCount, sizeof(Edge), cmpEdges);

    int parent[V], rank[V] = {0};
    for (int i = 0; i < V; i++) parent[i] = i;

    int totalCost = 0;
    int mstEdges = 0;
    int step = 0;

    printf("\n=== SORU 2: KRUSKAL ALGORITMASI ===\n");
    printf("Siralanan kenarlar: ");
    for (int i = 0; i < edgeCount; i++) {
        printf("(%s-%s:%d)%s",
               NODE_NAMES[edges[i].u], NODE_NAMES[edges[i].v], edges[i].w,
               (i + 1 < edgeCount) ? ", " : "\n");
    }

    for (int i = 0; i < edgeCount && mstEdges < V - 1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        step++;

        int pu = findParent(parent, u);
        int pv = findParent(parent, v);

        if (pu != pv) {
            unionSets(parent, rank, pu, pv);
            totalCost += w;
            mstEdges++;
            printf("Adim %d: (%s - %s) [w=%d] MST'ye eklendi | Toplam maliyet: %d\n",
                   step, NODE_NAMES[u], NODE_NAMES[v], w, totalCost);
        } else {
            printf("Adim %d: (%s - %s) [w=%d] CEVRIM OLUSTURUR -> Atlandi | Toplam maliyet: %d\n",
                   step, NODE_NAMES[u], NODE_NAMES[v], w, totalCost);
        }
    }
    printf("Kruskal MST Toplam Maliyeti: %d\n", totalCost);
}

/* ---------------- SORU 3: DIJKSTRA ---------------- */
static void printDistanceTable(int step, const char *note, const int dist[V], const bool visited[V]) {
    printf("  [%2d. %-24s] ", step, note);
    for (int i = 0; i < V; i++) {
        if (dist[i] >= INF) {
            printf("%s:INF%c ", NODE_NAMES[i], visited[i] ? '*' : ' ');
        } else {
            printf("%s:%2d%c ", NODE_NAMES[i], dist[i], visited[i] ? '*' : ' ');
        }
    }
    printf("\n");
}

static void printPath(const int parent[V], int node) {
    if (node == -1) return;
    if (parent[node] != -1) {
        printPath(parent, parent[node]);
        printf(" -> ");
    }
    printf("%s", NODE_NAMES[node]);
}

void dijkstraShortestPaths(const int graph[V][V], int src) {
    int dist[V];
    int parent[V];
    bool visited[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }
    dist[src] = 0;

    printf("\n=== SORU 3: DIJKSTRA ALGORITMASI (Baslangic: %s) ===\n", NODE_NAMES[src]);
    printf("Mesafe tablosu (* isareti dugumun kesinlestigini gosterir):\n");
    printDistanceTable(0, "Baslangic", dist, visited);

    int step = 0;
    for (int count = 0; count < V; count++) {
        int u = -1;
        int minDist = INF;
        for (int i = 0; i < V; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }
        if (u == -1) break;

        visited[u] = true;
        step++;
        char note[32];
        snprintf(note, sizeof(note), "Dugum %s secildi", NODE_NAMES[u]);
        printDistanceTable(step, note, dist, visited);

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] > 0 && dist[u] != INF) {
                if (dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    printf("\n%s dugumunden diger tum dugumlere en kisa yollar:\n", NODE_NAMES[src]);
    for (int i = 0; i < V; i++) {
        printf("  %s -> %s : Mesafe = %d | Yol: ", NODE_NAMES[src], NODE_NAMES[i], dist[i]);
        printPath(parent, i);
        printf("\n");
    }

    printf("\nKarsilastirma (Prim / Kruskal vs. Dijkstra):\n");
    printf("  - Prim ve Kruskal Minimum Kapsayan Agac (MST) bulur. Dijkstra ise baslangic dugumunden hedef dugumlere olan en kisa yollari bulur.\n");
    printf("  - Dijkstra ise %s dugumunden her hedef dugume olan en kisa yol agirliklarini"
           " (A->A:0, A->B:4, A->C:3, A->D:7) verir; \n  - Prim ve Kruskal en az toplam agirlikla agac olusturur ve olusan agacin maliyeti bu ornekte 10 bulunmustur.", NODE_NAMES[src]);
}

int main(void) {
    primMST(GRAPH, 0);          /* A = 0 */
    kruskalMST(GRAPH);
    dijkstraShortestPaths(GRAPH, 0); /* A = 0 */
    return 0;
}