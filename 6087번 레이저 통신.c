#include<stdio.h>
#define MAX 50000
typedef struct {
	int data[MAX][4];//x, y, 이동방향, cnt
	int front;
	int rear;
}que;
void initque(que* qu) {
	qu->front = 0;
	qu->rear = 0;
}
void peek(que* qu, int* x, int* y, int *dr, int *cnt) {
	*x = qu->data[qu->front][0];
	*y = qu->data[qu->front][1];
	*dr = qu->data[qu->front][2];
	*cnt = qu->data[qu->front][3];
	qu->front = (qu->front + 1) % MAX;
}
void enque(que* qu, int x, int y, int dr, int cnt) {
	qu->data[qu->rear][0] = x;
	qu->data[qu->rear][1] = y;
	qu->data[qu->rear][2] = dr;
	qu->data[qu->rear][3] = cnt;
	qu->rear = (qu->rear + 1) % MAX;
}
int isempty(que qu) {
	return qu.rear == qu.front ? 1 : 0;//비면 1 아니면 0
}
que qu;
int visita[100][100] = { 0 };//0은 꺾은횟수, 1은 빛방향
int visitb[100][100][4] = { 0 };//방향 0은 위, 1은 오른쪽, 2는 아래쪽, 3은 왼쪽
int bfs(int map[100][100], int W, int H, int xa, int ya, int xb, int yb) {
	for (int i = 0; i < 100; i++) {
		for (int c = 0; c < 100; c++) {
			visita[i][c] = 10000;
			visita[i][c] = 10000;
		}
	}
	int dx[4] = { 0, 1, 0, -1 };
	int dy[4] = { 1, 0,-1,0 };
	initque(&qu);
	enque(&qu, xa, ya, -10, -1);
	int x, y, dr, cnt;
	while (!isempty(qu)) {
		peek(&qu, &x, &y, &dr, &cnt);
		for (int i = 0; i < 4; i++) {
			if (i - dr == 2 || dr - i == 2) {
				continue;
			}
			int a = x + dx[i];
			int b = y + dy[i];
			printf("%d %d\n", a, b);
			if (a<0 || a > W-1 || b < 0 || b > H-1||map[b][a]==1) {//위치액세스위반
				continue;
			}
			if (dr != i) {
				cnt = cnt + 1;
			}
			if (visita[b][a] > cnt) {
				visita[b][a] = cnt;
				visitb[b][a][0] = 0;
				visitb[b][a][1] = 0;
				visitb[b][a][2] = 0;
				visitb[b][a][3] = 0;
				visitb[b][a][i] = 1;
				enque(&qu, a, b, i, cnt);
			}
			else if (visita[b][a] == cnt&&visitb[b][a][i]==0) {
				visitb[b][a][i] = 1;
				enque(&qu, a, b, i, cnt);
			}
			if (dr!=i) {
				cnt = cnt - 1;
			}
		}
	}
	for (int i = 0; i < H; i++) {
		for (int c = 0; c < W; c++) {
			if (visita[i][c] != 10000) { printf("%d ", visita[i][c]); }
			else { printf("-1 "); }
		}
		puts("");
	}
	return visita[yb][xb];
}
int main() {
	int map[100][100];
	int W, H;
	scanf_s("%d %d", &W, &H);
	getchar();
	int xa=-1, ya, xb, yb;
	for (int i = 0; i < H; i++) {
		for (int c = 0; c < W; c++) {
			char k = getchar();
			if (k == '.') {
				map[i][c] = 0;//빈공간
			}
			else if (k == '*') {
				map[i][c] = 1;//벽
			}
			else if (k == 'C') {
				map[i][c] = 2;
				if (xa == -1) {
					xa = c;
					ya = i;
				}
				else {
					xb = c;
					yb = i;
				}
			}
		}
		getchar();
	}
	/*for (int i = 0; i < H; i++) {
		for (int c = 0; c < W; c++) {
			printf("%d ", map[i][c]);
		}
		puts("");
	}*/
	int result = bfs(map, W, H, xa, ya, xb, yb);
	printf("%d", result);
}
/*디버그
enque에서 a와 b를 서로 바꿔서적음
cnt를 +1하고 마무리단계에서 -1해서 복구하는 작업을 했어야 했는데 중간에 continue가 들어가서 cnt가 비정상적으로 증가
*/