#include<stdio.h>
#include<math.h>
int main() {
	int N = 0, M = 0;
	int a[10][10] = { 0 };
	scanf_s("%d %d", &N, &M);
	for (int i = 1; i <= N; i++) {
		for (int c = 1; c <= M; c++) {
			scanf_s("%1d", &a[i][c]);
		}
	}
	int max=N;
	if (N < M) { max = M; }
	int k = -1;
	int num = 0;
	for (int i = 1; i <= N; i++) {//세로시작점
		for (int c = 1; c <= M; c++) {//가로시작점
			for (int x = -M; x <= M; x++) {//x공차
				for (int y = -N; y <= N; y++) {//y공차
					if (x == 0 && y == 0) { continue; }
					for (int v = 1; v <= max; v++) {
						int count = 0;
						for (int n = 1; n <= v; n++) {//숫자제조
							int xp = c + (x * count);
							int yp = i + (y * count);
							if (xp <= M && xp >= 1 && yp <= N && yp >= 1) {
								num += a[yp][xp] * (int)pow(10, count);
								count++;
							}
							else { break; }
						}
						/*printf("%d %d\n", num, count);*/
						int root = (int)sqrt(num);
						root = root * root;
						if (k < num && root == num) { k = num; }
						num = 0;
					}
				}
			}
		}
	}
	/*for (int i = 1; i <= N; i++) {
		for (int c = 1; c <= M; c++) {
			printf("%d ", a[i][c]);
		}
		puts("");
	}*/
	if (k == -1) { printf("-1\n"); }
	else { printf("%d\n", k); }
}