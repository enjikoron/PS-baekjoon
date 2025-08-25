#include<stdio.h>
int ask[1000001][2];
int dp[2000][2000] = { 0 };
int main() {
	int N;
	scanf_s("%d", &N);
	int n[2000];
	for (int i = 0; i < N; i++) {
		scanf_s("%d", &n[i]);
	}
	for (int i = 0; i < N; i++) {
		dp[i][i] = 1;
		int left = i - 1;
		int right = i;
		while (left>=0&&right<N&&n[left] == n[right]) {
			dp[left--][right++] = 1;
		}
		left = i - 1;
		right = i + 1;
		while (left >= 0 && right < N && n[left] == n[right]) {
			dp[left--][right++] = 1;
		}
	}
	int M;
	scanf_s("%d", &M);
	for (int i = 0; i < M; i++) {
		scanf_s("%d %d", &ask[i][0], &ask[i][1]);
		printf("%d\n", dp[ask[i][0] - 1][ask[i][1] - 1]);
	}
}