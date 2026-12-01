#include <stdio.h>

#define MAX 6

int adj[MAX][MAX] = {0};

void kenarEkle(int u, int v) {
    // TODO: Yönsüz graf için komşuluk matrisini güncelleyin
    if (u >= 0 && u < MAX && v >= 0 && v < MAX) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }
}

void BFS(int baslangic) {
    int ziyaretEdildi[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;

    // TODO: Kuyruk kullanarak BFS algoritmasını tamamlayın
    ziyaretEdildi[baslangic] = 1;
    queue[rear++] = baslangic;

    while (front < rear) {
        int aktif = queue[front++];
        printf("%d ", aktif);

        for (int i = 0; i < MAX; i++) {
            if (adj[aktif][i] == 1 && !ziyaretEdildi[i]) {
                ziyaretEdildi[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

void DFS(int dugum, int ziyaretEdildi[]) {
    // TODO: Özyinelemeli (recursive) DFS algoritmasını tamamlayın
    ziyaretEdildi[dugum] = 1;
    printf("%d ", dugum);

    for (int i = 0; i < MAX; i++) {
        if (adj[dugum][i] == 1 && !ziyaretEdildi[i]) {
            DFS(i, ziyaretEdildi);
        }
    }
}

int main() {
    kenarEkle(0, 1); kenarEkle(0, 2); kenarEkle(0, 4);
    kenarEkle(1, 4); kenarEkle(2, 3); kenarEkle(2, 4);
    kenarEkle(2, 5); kenarEkle(3, 4); kenarEkle(3, 5);
    kenarEkle(4, 5);

    printf("BFS Ciktisi (Baslangic 0): ");
    BFS(0);

    int ziyaret[MAX] = {0};
    printf("\nDFS Ciktisi (Baslangic 0): ");
    DFS(0, ziyaret);
    printf("\n");

    return 0;
}