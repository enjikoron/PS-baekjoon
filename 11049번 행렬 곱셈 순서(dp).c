#include<stdio.h>
long long int dp[500][500] = { 0 };
int main() {
	long long int N;
	scanf_s("%lld", &N);
	long long int n[500][2];
	for (long long int i = 0; i < N; i++){//0은 r, 1은 c
		scanf_s("%lld %lld", &n[i][0], &n[i][1]);
	}
	for (long long int i = 2; i <= N; i++) {//i는 길이
		for (long long int c = 0; c + i <= N; c++) {
			long long int left = c;
			long long int right = c + i - 1;
			long long int min = 10000000000000000;
			for (int q = c; q < c + i -1; q++) {
				long long int k = dp[c][q] + dp[q+1][c + i - 1];
				long long int result = n[c][0] * n[q][1] * n[c + i - 1][1] + k;
				if (min > result) { min = result; }
			}
			dp[left][right] = min;
		}
	}
	printf("%lld", dp[0][N - 1]);
}
/*디버그: 구간을 두 구간으로 나누는데 왼쪽행렬의 끝과 오른쪽행렬의 시작이 겹침
min을 큰 수로 설정할 때 자료형을 넘어서 오버플러우남.*/