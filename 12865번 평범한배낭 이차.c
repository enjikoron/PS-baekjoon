#include<stdio.h>
typedef struct STUFF
{
	int weight;
	int value;
};
int dp[100][100001];
int compare(int a, int b) {
	return a > b ? a : b;
}
/*int max(int weight, int stage, struct STUFF stuff[100], int dp[100][100001], int N) {
	if (stage == N) { return 0; }
	if (dp[stage][weight] != -1) { return dp[stage][weight]; }
	if (stuff[stage].weight > weight) {//만약 해당 단계의 물건이 남은 무게보다 크면 다음단계로 넘어간다.
		dp[stage][weight] = max(weight, stage + 1, stuff, dp, N);
		return dp[stage][weight];
	}
	int a = max(weight - stuff[stage].weight, stage + 1, stuff, dp, N) + stuff[stage].value;
	int b = max(weight, stage + 1, stuff, dp, N);
	dp[stage][weight] = compare(a, b);
	return dp[stage][weight];
}*/
int main() {
	int N, K;
	scanf_s("%d %d", &N, &K);
	struct STUFF stuff[100];
	for (int i = 0; i < N; i++) {
		scanf_s("%d %d", &stuff[i].weight, &stuff[i].value);
	}

	for (int i = 0; i < 100; i++) {
		for (int j = 0; j < 100001; j++) {
			dp[i][j] = 0;
		}
	}
	for (int i = N - 1; i >= 0; i--) {
		for (int c = 0; c <= K; c++) {
			if (i == N - 1 && stuff[i].weight <= c) {
				dp[i][c] = stuff[i].value;
				continue;
			}
			else if (i == N - 1) {
				continue;
			}
			if (stuff[i].weight > c) {
				dp[i][c] = dp[i + 1][c];
				continue;
			}
			dp[i][c] = compare(dp[i + 1][c - stuff[i].weight] + stuff[i].value, dp[i + 1][c]);
		}
	}
	printf("%d", dp[0][K]);
	//printf("%d", max(K, 0, stuff, dp, N));
	return 0;
}