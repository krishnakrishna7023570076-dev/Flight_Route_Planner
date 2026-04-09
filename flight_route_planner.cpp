#include <stdio.h>
#include <string.h>

#define INF 99999
#define MAX 10

int main() {
    int n, i, j, k;

    char airport[MAX][20];

    printf("Enter number of airports: ");
    scanf("%d", &n);

    // Input airport names
    printf("Enter airport names:\n");
    for(i = 0; i < n; i++) {
        scanf("%s", airport[i]);
    }

    int dist[MAX][MAX];
    int next[MAX][MAX];   // for path tracking

    // Input matrix
    printf("\nEnter distance matrix (99999 for no route):\n");
    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            scanf("%d", &dist[i][j]);

            if(dist[i][j] != INF && i != j)
                next[i][j] = j;
            else
                next[i][j] = -1;
        }
    }

    // Floyd-Warshall Algorithm
    for(k = 0; k < n; k++) {
        for(i = 0; i < n; i++) {
            for(j = 0; j < n; j++) {
                if(dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];  // update path
                }
            }
        }
    }

    // Print shortest distance matrix
    printf("\nShortest Distance Matrix:\n   ");
    for(i = 0; i < n; i++)
        printf("%s ", airport[i]);

    printf("\n");

    for(i = 0; i < n; i++) {
        printf("%s ", airport[i]);
        for(j = 0; j < n; j++) {
            if(dist[i][j] == INF)
                printf("INF ");
            else
                printf("%3d ", dist[i][j]);
        }
        printf("\n");
    }

    // Show paths
    printf("\nShortest Routes:\n");
    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            if(i != j && next[i][j] != -1) {
                printf("%s -> %s : %s", airport[i], airport[j], airport[i]);

                int u = i;
                while(u != j) {
                    u = next[u][j];
                    printf(" -> %s", airport[u]);
                }

                printf(" (Cost: %d)\n", dist[i][j]);
            }
        }
    }

    return 0;
}

