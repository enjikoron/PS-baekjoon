#include<stdio.h>
#define INT 2147483647
int max(int a, int b) {
	return a > b ? a : b;
}
int main() {
	int N, M;
	scanf_s("%d %d", &N, &M);
	int app[100];
	for (int i = 0; i < N; i++) {
		scanf_s("%d", &app[i]);
	}
	int cost[100];
	int max_cost = 0;
	for (int i = 0; i < N; i++) {
		scanf_s("%d", &cost[i]);
		max_cost += cost[i];
	}
	int dp[10001] = { 0 };
	int min = INT;
	for (int i = 0; i < N; i++) {
		for (int c = max_cost; c >= cost[i]; c--) {
			dp[c] = max(dp[c], dp[c - cost[i]] + app[i]);
			if (dp[c] >= M) {
				if (min > c) {
					min = c;
				}
			}
		}
	}
	printf("%d", min);
}