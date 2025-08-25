#include<stdio.h>
int N, A[1000];
int dp[1000][2];
int result[1000];
int main() {
	scanf_s("%d", &N);
	for (int i = 0; i < N; i++) {
		scanf_s("%d", &A[i]);
	}
	for (int i = 0; i < N; i++) {
		dp[i][0] = 1;//자기자신을 선택하는 경우의 길이
		dp[i][1] = -1;//이전번호(없으므로-1)
	}
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < i; j++) {
			if (A[i] > A[j]) {
				if (dp[i][0] < dp[j][0] + 1) {
					dp[i][0] = dp[j][0] + 1;
					dp[i][1] = j;
				}
			}
		}
	}
	int max = 0;
	int maxv = dp[0][0];
	for (int i = 1; i < N; i++) {
		if (maxv < dp[i][0]) {
			max = i;
			maxv = dp[i][0];
		}
	}
	int count = 0;
	int next=max;
	while (next != -1) {
		result[count++] = A[next];
		next = dp[next][1];
	}
	count--;
	printf("%d\n", maxv);
	for (int i = count; i >= 0; i--) {
		printf("%d ", result[i]);
	}
}