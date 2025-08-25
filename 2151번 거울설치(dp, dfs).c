#include<stdio.h>
#define INF 10000000
int dx[4] = { 1, -1, 0, 0 };//0은 오른쪽 1은 왼쪽 2는 아랫쪽 3은 윗쪽
int dy[4] = { 0, 0, 1, -1 };
int min(int x, int y, int z) {
	int result = x;
	if (result > y) { result = y; }
	if (result > z) { result = z; }
	return result;
}
int nd(int dir, int mir, int* mid) {
	if (dir == 0) {
		if (mir == 0) {
			*mid = 0;
			return 3;
		}
		else { *mid = 1; return 2; }
	}
	if (dir == 1) {
		if (mir == 0) {
			*mid = 1;
			return 2;
		}
		else { *mid = 0;  return 3; }
	}
	if (dir == 2) {
		if (mir == 0) {
			*mid = 0;
			return 1;
		}
		else { *mid = 0;  return 0; }
	}
	if (dir == 3) {
		if (mir == 0) {
			*mid = 1;
			return 0;
		}
		else { *mid = 1;  return 1; }
	}
}
int dp[50][50][4][2] = {0};
int recall(int home[50][50], int mirror[50][50][2][2], int x, int y, int dir, int N, int num) {
	int nx = x + dx[dir];
	int ny = y + dy[dir];
	if (nx < 0 || nx >= N || ny < 0 || ny >= N || home[ny][nx] == 1) { return INF; }
	if (dp[ny][nx][dir][0] <= num) {
		return dp[ny][nx][dir][1];
	}
	if (home[ny][nx] == 2) {
		if (dp[ny][nx][dir][0] > num) {
			dp[ny][nx][dir][0] = num;
			dp[ny][nx][dir][1] = num;
		}
		return dp[ny][nx][dir][1];
	}
	dp[ny][nx][dir][0] = num;
	if (home[ny][nx] == 0) { dp[ny][nx][dir][1] = recall(home, mirror, nx, ny, dir, N, num); return dp[ny][nx][dir][1]; }
	int r1 = INF, r2 = INF;
	int mid1, mid2;
	int dir1 = nd(dir, 0, &mid1);
	int dir2 = nd(dir, 1, &mid2);
	int r3 = recall(home, mirror, nx, ny, dir, N, num);
	if (mirror[ny][nx][0][mid1] > num) {
		mirror[ny][nx][0][mid1] = num;
		r1 = recall(home, mirror, nx, ny, dir1, N, num+1);
	}
	if (mirror[ny][nx][1][mid2] > num) {
		mirror[ny][nx][1][mid2] = num;
		r2 = recall(home, mirror, nx, ny, dir2, N, num + 1);
	}
	dp[ny][nx][dir][1] = min(r1, r2, r3);
	printf("%d %d %d\n", nx, ny, dp[ny][nx][dir][1]);
	return dp[ny][nx][dir][1];
}
int main() {
	int N;
	scanf_s("%d", &N);
	getchar();
	int home[50][50];
	int x=-1, y=-1;
	for (int i = 0; i < N; i++) {
		for (int c = 0; c < N; c++){
			char k = getchar();
			if (k == '*')home[i][c] = 1;//벽
			else if (k == '#') { 
				if (x==-1) {
					home[i][c] = 1;
					x = c; y = i;
				}
				else {
					home[i][c] = 2;
				}
			}//문
			else if (k == '!')home[i][c] = 3;//거울
			else home[i][c] = 0;//공기
		}
		getchar();
	}
	int mirror[50][50][2][2] = {0};
	for (int i = 0; i < 50; i++) {
		for (int c = 0; c < 50; c++) {
			mirror[i][c][0][0] = INF;
			mirror[i][c][1][0] = INF;
			mirror[i][c][0][1] = INF;
			mirror[i][c][1][1] = INF;
			for (int k = 0; k < 4; k++) {
				dp[i][c][k][0] = INF;
				dp[i][c][k][1] = INF;
			}
		}
	}
	int result = INF;
	for (int i = 0; i < 4; i++) {
		int k = recall(home, mirror, x, y, i, N, 0);
		printf("k %d\n", k);
		if (result > k) {
			result = k;
		}
	}
	printf("%d", result);
}