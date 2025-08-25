#include<stdio.h>
#include<string.h>
int route[100][100][100];
int main() {
	int N, M, K;
	scanf_s("%d %d %d", &N, &M, &K);
	getchar();
	char map[100][100];
	int result = 0;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			map[i][j] = getchar();
		}
		getchar();
	}
	char str[100];
	fgets(str, sizeof(str), stdin);
	str[strcspn(str, "\n")] = '\0';
	int size = strlen(str);
	for (int r = 0; r < N; r++) {
		for (int c = 0; c < M; c++) {
			if (map[r][c] == str[0]) {
				route[r][c][0] = 1;
			}
		}
	}
	int dx[4] = { 0, 0, 1, -1 };
	int dy[4] = { 1, -1, 0, 0 };
	for (int i = 0; i < size-1; i++) {
		for (int r = 0; r < N; r++) {
			for (int c = 0; c < M; c++) {
				if (map[r][c]!=str[i]) { continue; }
				if (route[r][c][i] == 0) { continue; }
				for (int d = 0; d < 4; d++) {
					int y = r;
					int x = c;
					for (int l = 0; l < K; l++) {
						x += dx[d];
						y += dy[d];
						if (x < 0 || x >= M || y < 0 || y >= N) {
							break;
						}
						if (map[y][x]==str[i+1]) {
							route[y][x][i+1] += (route[r][c][i]);
						}
					}
				}
			}
		}
	}
	for (int r = 0; r < N; r++) {
		for (int c = 0; c < M; c++) {
			if (map[r][c]==str[size-1]) {
				result += route[r][c][size-1];
			}
		}
	}
	printf("%d", result);
}