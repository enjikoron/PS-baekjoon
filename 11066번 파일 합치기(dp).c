#include<stdio.h>
int dp[500][500] = { 0 };
int sum[500][500] = { 0 };
int recur(int dp[500][500], int book[500], int left, int right) {
	if (left == right) {//리스트내 left~right구간에서 가능한 최솟값 계산
		return 0;
	}
	if (left + 1 == right) {
		return book[left]+book[right];
	}
	if (dp[left][right] != 0) {
		return dp[left][right];
	}
	int min = 100000000;
	for (int i = left; i < right; i++) {
		int a=recur(dp, book, left, i);
		int b=recur(dp, book, i+1, right);
		int suma=0;
		int sumb=0;
		if (sum[left][i] == 0) {
			for (int c = left; c <= i; c++) {
				suma += book[c];
			}
			sum[left][i] = suma;
		}
		else { suma = sum[left][i]; }
		if (sum[i+1][right] == 0) {
			for (int c = i+1; c <= right; c++) {
				sumb += book[c];
			}
			sum[i+1][right] = sumb;
		}
		else { sumb = sum[i+1][right]; }
		if (a + b + suma + sumb < min) {
			min = a + b + suma + sumb;
		}
	}
	dp[left][right] = min;
	return min;
}
int main() {
	int T;
	scanf_s("%d", &T);
	for (int i = 0; i < T; i++) {
		int K;
		scanf_s("%d", &K);
		int book[500];
		for (int i = 0; i < K; i++) {
			scanf_s("%d", &book[i]);
		}
		for (int i = 0; i < 500; i++) {
			for (int c = 0; c < 500; c++) {
				dp[i][c] = 0;
				sum[i][c] = 0;
			}
		}
		int result = recur(dp, book, 0, K - 1);
		printf("%d\n", result);
	}
}