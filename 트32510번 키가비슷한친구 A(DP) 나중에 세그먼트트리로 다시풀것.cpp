#include<stdio.h>
int A[200001];
int dp[1000001] = { 0 };
int skip[1000001] = { 0 };
int main() {
	int T;
	scanf_s("%d", &T);
	for (int test = 1; test <= T; test++) {
		int N, K;
		for (int i = 0; i < 1000001; i++) {
			skip[i] = -1;
		}
		scanf_s("%d %d", &N, &K);
		for (int i = 0; i < N; i++) {
			scanf_s("%d", &A[i]);
			int max = A[i] + K;
			for (int j = A[i]; j <= max; j++) {
				if (skip[j] == -1) { dp[j] = i; skip[j] = max; }
				else { j = skip[j]; }
			}
		}
		long long int result = 0;
		for (int i = 0; i < N; i++) {
			result += (i - dp[A[i]]);
		}
		printf("Case #%d\n%lld\n", test, result);
	}
}
/*디버그: result가 너무 커져서 overflow가 났었음. overflow 조심*/