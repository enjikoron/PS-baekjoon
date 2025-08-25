#include<stdio.h>
int dp[10000001] = { 0 };
int main() {
	int X;
	scanf_s("%d", &X);
	int c=0;
	for (size_t i = 1; i < X; i++) {
		if (dp[i * 3] == 0) { dp[i * 3] = dp[i] + 1; }
		if (dp[i * 2] == 0) { dp[i * 2] = dp[i] + 1; }
		else if (dp[i * 2] > dp[i] + 1){ dp[i * 2] = dp[i] + 1; }
		if (dp[i + 1] == 0) { dp[i + 1] = dp[i] + 1; }
		else if (dp[i + 1] > dp[i] + 1) { dp[i + 1] = dp[i] + 1; }
	}
	printf("%d", dp[X]);
}