#include<stdio.h>
#define INF 1000000000
int road[401][401];
int max(int a, int b) {
	return a > b ? a : b;
}
int min(int a, int b) {
	return a < b ? a : b;
}
int main() {
	int V, E;
	scanf_s("%d %d", &V, &E);
	for (int i = 0; i < 401; i++) {
		for (int c = 0; c < 401; c++) {
			road[i][c] = INF;
		}
	}
	for (int i = 0; i < E; i++) {
		int a, b, c;
		scanf_s("%d %d %d", &a, &b, &c);
		road[a][b] = c;
	}
	for (int k = 1; k <= V; k++) {//경유지
		for (int i = 1; i <= V; i++) {//출발
			for (int c = 1; c <= V; c++) {//도착
				road[i][c] = min(road[i][c], road[i][k] + road[k][c]);
			}
		}
	}
	int result = INF;
	for (int i = 1; i < 401; i++) {
		result = min(result, road[i][i]);
	}
	if (result == INF) { puts("-1"); return 0; }
	printf("%d", result);
	return 0;
}