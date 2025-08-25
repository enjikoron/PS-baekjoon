#include<stdio.h>
#define INF 100000000
int biton(int value, int pos) {
	return value | (1 << (pos));
}
int bitoff(int value, int pos) {
	return value | ~(1 << (pos));
}
int isbit(int value, int pos) {
	return (value & (1 << (pos))) != 0;
}
int min(int a, int b) {
	return a > b ? b : a;
}
int W[17][17];
int dp[131072][16];
int main() {
	int N;
	scanf_s("%d", &N);
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			scanf_s("%d", &W[i][j]);
		}
	}
	for (int i = 0; i < 131072; i++) {
		for (int c = 0; c < 16; c++) {
			dp[i][c] = INF;
		}
	}
	dp[biton(0, 0)][0] = 0;
	int full = 0;
	for (int i = 0; i < N; i++) {
		full = biton(full, i);
	}
	for (int k = 0; k < (1<<N); k++) {//방문비트
		for (int i = 0; i < N; i++) {//현재위치
			if (dp[k][i] == INF)continue;//도달한적있었는지어뷰
			if (!isbit(k, i))continue;//그리고 현재위치가 방문비트에 포함되어있는지여부
			for (int c = 0; c < N; c++) {//다음방문위치
				if (isbit(k, c))continue;
				if (W[i][c] == 0)continue;
				int next = k | (1 << c);//c위치 비트켜기
				dp[next][c] = min(dp[next][c], dp[k][i] + W[i][c]);//비교하기
			}
		}
	}
	int result = INF;
	for (int i = 1; i < N; i++) {
		if (W[i][0] == 0)continue;
		result = min(result, dp[full][i] + W[i][0]);
	}
	printf("%d\n", result);
}