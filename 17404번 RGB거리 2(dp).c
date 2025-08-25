#include<stdio.h>
#define MAX 100000
#define INF 10000000
int dp[3][3][1000];//최초색, 위치색, 위치, 비용
int min(int a, int b) {
	return a > b ? b : a;
}
int main() {
	for (int i = 0; i < 1000; i++) {
		for (int j = 0; j < 3; j++) {
			for (int c = 0; c < 3; c++) {
				dp[j][c][i] = INF;
			}
		}
	}
	int N;
	int home[1000][3];
	scanf_s("%d", &N);
	for (int i = 0; i < N; i++) {
		scanf_s("%d %d %d", &home[i][0], &home[i][1], &home[i][2]);//빨 초 파
	}
	int result=INF;
	dp[0][0][0] = home[0][0];
	dp[1][1][0] = home[0][1];
	dp[2][2][0] = home[0][2];
	for (int i = 1; i < N-1; i++) {//새로운위치
		for (int j = 0; j < 3; j++) {//최초색
			for (int c = 0; c < 3; c++) {//이전위치색
				if (dp[j][c][i - 1] == INF)continue;//
				for (int d = 0; d < 3; d++) {
					if (d == c) { continue; }
					dp[j][d][i] = min(dp[j][d][i], dp[j][c][i - 1] + home[i][d]);
				}
			}
		}
	}
	for (int i = 0; i < 3; i++) {//최초색
		for (int j = 0; j < 3; j++) {//이전위치색
			if (dp[i][j][N - 2] == INF)continue;
			for (int c = 0; c < 3; c++) {//현재색
				if (c == i || c == j)continue;
				dp[i][c][N-1] = min(dp[i][c][N-1], dp[i][j][N-2] + home[N-1][c]);
				result = min(dp[i][c][N - 1], result);
			}
		}
	}
	printf("%d", result);
}
/*디버그: 변수 헷갈리지 않게 의미를 담아서 일관성있게 사용하자*/