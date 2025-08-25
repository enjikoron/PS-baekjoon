#include<stdio.h>
#define MAX 1600000
long long int dp[MAX];
int skip[MAX];
long long int fibonacci(long long int n) {
	if (n == 0) {
		return 0;
	}
	if (n == 1) {
		return 1;
	}
	if (dp[n] != 0) {
		return dp[n];
	}
	dp[n] = (fibonacci(n - 1) + fibonacci(n - 2))%1000000;
	return dp[n];
}
int main() {
	long long int remainder;
	long long int n;
	scanf_s("%lld", &n);
	n = n % 1500000;
	long long int result;
	for (int i = 0; i <= n; i++) {
		result = fibonacci(i);
	}
	printf("%lld", result);
}