#include<stdio.h>
#define div 1000000003
int N, K, result;
int dp[1000][1002];
int main() {
	scanf_s("%d %d", &N, &K);
	dp[0][1] = 1;
	dp[0][0] = 1;
	dp[1][1] = 1;
	dp[1][0] = 1;
	for (int i = 0; i < N; i++) {
		dp[i][0] = 1;
		dp[i][1] = i;
	}
	for (int i = 2; i < N; i++) {
		for (int j = 1; j <= i + 1; j++) {
			dp[i][j] = (dp[i - 1][j] + dp[i - 2][j - 1])%div;
		}
	}
	printf("%d", (dp[N - 1][K] + dp[N - 3][K-1])%div);
}