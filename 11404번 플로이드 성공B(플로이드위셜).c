#include<stdio.h>
#define INF 1000000
#define MAX 100000
#define MAX_CITY 100
int main() {
	int n, m;
	scanf_s("%d %d", &n, &m);
	int bus[MAX_CITY+1][MAX_CITY + 1];
	int distance[MAX_CITY + 1][MAX_CITY + 1];
	for (int i = 0; i < MAX_CITY + 1; i++) {
		for (int c = 0; c < MAX_CITY + 1; c++) {
			bus[i][c] = INF;
			if (i != c) { distance[i][c] = INF; }
			else { distance[i][c] = 0; }
		}
	}
	for (int i = 0; i < m; i++) {
		int a, b, c;
		scanf_s("%d %d %d", &a, &b, &c);
		if (bus[a][b] > c) { bus[a][b] = c; }
	}
	for (int k = 1; k <= n; k++) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (bus[i][j] > bus[i][k] + bus[k][j]) {
					bus[i][j] = bus[i][k] + bus[k][j];
				}
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int c = 1; c <= n; c++) {
			if (bus[i][c] == INF||i==c) { printf("0 ");  continue; }
			printf("%d ", bus[i][c]);
		}
		puts("");
	}
}