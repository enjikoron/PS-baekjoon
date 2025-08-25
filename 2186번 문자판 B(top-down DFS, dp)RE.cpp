#include<stdio.h>
#include<string.h>
int dp[100][100][100];
int N, M, K;
char map[100][100];
char str[100];
int size;
int dx[4] = { 0, 0, 1, -1 };
int dy[4] = { 1, -1, 0, 0 };
int dfs(int r, int c, int inx) {
	if (dp[r][c][inx] != -1) { return dp[r][c][inx]; }
	if (size - 1 == inx) { return 1; }
	int result = 0;
	for (int d = 0; d < 4; d++) {
		int x = c;
		int y = r;
		for (int l = 0; l < K; l++) {
			y += dy[d];
			x += dx[d];
			if (x < 0 || x >= M || y < 0 || y >= N) { break; }
			if (map[y][x] == str[inx + 1]) {
				result += dfs(y, x, inx + 1);
			}
		}
	}
	return dp[r][c][inx] = result;
}
int main() {
	scanf_s("%d %d %d", &N, &M, &K);
	getchar();
	int result = 0;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			map[i][j] = getchar();
		}
		getchar();
	}
	fgets(str, sizeof(str), stdin);
	str[strcspn(str, "\n")] = '\0';
	size = strlen(str);
	for (int r = 0; r < 100; r++) {
		for (int c = 0; c < 100; c++) {
			for (int k = 0; k < 100; k++) {
				dp[r][c][k] = -1;
			}
		}
	}
	for (int r = 0; r < N; r++) {
		for (int c = 0; c < M; c++) {
			if (map[r][c] == str[0]) {
				result += dfs(r, c, 0);
			}
		}
	}
	printf("%d", result);
}