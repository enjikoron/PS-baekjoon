#include<stdio.h>
#define INF 1000000000
#define MAX 100000
typedef struct {
	int near[101];
	int nearcount;
}CITY;
CITY city[101];
int Min(int a, int b) {
	return a < b ? a : b;
}
int main() {
	int n, m;
	scanf_s("%d %d", &n, &m);
	int bus[101][101];
	int distance[101][101];
	for (int i = 0; i < 101; i++) {
		for (int c = 0; c < 101; c++) {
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
	for (int i = 0; i < 101; i++) {
		city[i].nearcount = 0;
		for (int c = 1; c <= n; c++) {
			if (bus[i][c] != INF) {
				city[i].near[city[i].nearcount++] = c;
			}
		}
	}
	int visit[101][101] = { 0 };
	for (int i = 1; i <= n; i++) {
		for (int c = 0; c < n-1; c++) {
			int min = INF;
			int spot = -1;
			for (int d = 1; d <= n; d++) {
				if (min > distance[i][d]&&visit[i][d]==0) {
					min = distance[i][d];
					spot = d;
				}
			}
			visit[i][spot] = 1;
			for (int d = 0; d < city[spot].nearcount; d++) {
				distance[i][city[spot].near[d]] = Min(distance[i][city[spot].near[d]], distance[i][spot] + bus[spot][city[spot].near[d]]);
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int c = 1; c <= n; c++) {
			if (distance[i][c] == INF) { printf("0 ");  continue; }
			printf("%d ", distance[i][c]);
		}
		puts("");
	}
}