#include<stdio.h>
int dp[10000001] = { 0 };
int prev[10000001] = { 0 };
int main() {
	int X;
	scanf_s("%d", &X);
	int c = 0;
	for (size_t i = 1; i < X; i++) {
		if (i*3<=X&&dp[i * 3] == 0) {
			dp[i * 3] = dp[i] + 1;
			prev[i * 3] = i;
	}
		if (i*2<=X&&(dp[i * 2] == 0 || dp[i * 2] > dp[i] + 1)) {
			dp[i * 2] = dp[i] + 1;
			prev[i * 2] = i;
		}
		if (i+1<=X&&(dp[i + 1] == 0 || dp[i + 1] > dp[i] + 1)) {
			dp[i + 1] = dp[i] + 1;
			prev[i + 1] = i;
		}
	}

	int a=X;
	for (int i = 0; i < dp[X]; i++) {
		printf("%d\n", prev[a]);
		a = prev[a];
	}
	puts("");
	printf("%d", dp[X]);
	
}