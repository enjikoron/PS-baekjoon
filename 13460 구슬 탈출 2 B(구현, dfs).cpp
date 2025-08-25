#include<stdio.h>
#include<string.h>
#define INF 1000000
int visit[10][10][10][10];//빨간구슬위치, 파란구슬위치, 거기에도달하기까지 움직인횟수
int map[10][10];
int N, M;
int dy[4] = { 0, 0, -1, 1 };
int dx[4] = { 1, -1, 0, 0 };
int dfs(int xR, int yR, int xB, int yB, int count) {
	if (count > 10) { return INF; }
	printf("%d\n", count);
	for (int i = 0; i < N; i++) {
		for (int c = 0; c < M; c++) {
			if (c == xR && i == yR) {
				printf("R");
				continue;
			}
			if (c == xB && i == yB) {
				printf("B");
				continue;
			}
			if (map[i][c] == 1) { printf("#"); }
			if (map[i][c] == 2) { printf("0"); }
			else if (map[i][c] == 0) { printf("."); }
		}
		puts("");
	}
	puts("------------------------------");
	int result[4];
	for (int i = 0; i < 4; i++) {
		result[i] = INF;
	}
	int op = 0;
	for (int i = 0; i < 4; i++) {
		int nxR = xR;
		int nyR = yR;
		int nxB = xB;
		int nyB = yB;
		int stopR = 0;
		int stopB = 0;
		int goal = 0;
		while (1) {
			if (stopR == 0) {
				nxR += dx[i];
				nyR += dy[i];
			}
			if (stopB == 0) {
				nxB += dx[i];
				nyB += dy[i];
			}
			if (map[nyR][nxR] == 1) {
				nxR -= dx[i];
				nyR -= dy[i];
				stopR = 1;
			}
			if (map[nyB][nxB] == 1) {
				nxB -= dx[i];
				nyB -= dy[i];
				stopB = 1;
			}
			if (map[nyR][nxR] == 2) {
				goal = 1;
				stopR = 1;
			}
			if (map[nyB][nxB] == 2) {
				stopB = 2;
				break;
			}
			if (nxR == nxB && nyR == nyB) {
				if (stopR == 1) {
					nxB -= dx[i];
					nyB -= dy[i];
					stopB = 1;
				}
				else if (stopB == 1) {
					nxR -= dx[i];
					nyR -= dy[i];
					stopR = 1;
				}
			}
			if (stopR == 1 && stopB == 1) {
				break;
			}
		}
		if (stopB == 2) { continue; }
		if (goal == 1) { return count + 1; }
		if (visit[nyR][nxR][nyB][nxB] <= count + 1) { continue; }
		else { visit[nyR][nxR][nyB][nxB] = count + 1; }
		op = 1;
		result[i] = dfs(nxR, nyR, nxB, nyB, count + 1); 
	}
	if (op == 0) { return INF; }
	int min = INF;
	for (int i = 0; i < 4; i++) {
		if (min > result[i]) { min = result[i]; }
	}
	return min;
}
int main() {
	int xR, yR;
	int xB, yB;
	memset(visit, INF, sizeof(visit));
	scanf_s("%d %d", &N, &M); getchar();
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			char k = getchar();
			if (k == '#')map[i][j] = 1;
			else if (k == 'O')map[i][j] = 2;
			else if (k == 'R') {
				map[i][j] = 0;
				xR = j;
				yR = i;
			}
			else if (k == 'B') {
				map[i][j] = 0;
				xB = j;
				yB = i;
			}
			else {
				map[i][j] = 0;
			}
		}
		getchar();
	}
	int result = dfs(xR, yR, xB, yB, 0);
	if (result == INF) { puts("-1"); }
	else {
		printf("%d", result);
	}
}