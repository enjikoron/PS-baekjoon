#include<stdio.h>
#define MAX 10000000
short int dy[4] = { -1, 1, 0, 0 };
short int dx[4] = { 0,0,-1,1 };
typedef struct {
	short int data[MAX][2];
	short int cnt[MAX];
	int front;
	int rear;
}Queue;
void initque(Queue* que) {
	que->front = 0;
	que->rear = que->front;
}
void insertque(Queue* que, int x, int y, int cnt) {
	que->data[que->rear][0] = x;
	que->data[que->rear][1] = y;
	que->cnt[que->rear] = cnt;
	que->rear = (que->rear + 1) % MAX;
}
void peek(Queue* que, int* x, int* y, int* cnt) {
	*x = que->data[que->front][0];
	*y = que->data[que->front][1];
	*cnt = que->cnt[que->front];
	que->front = (que->front + 1) % MAX;
}
int isempty(Queue* que) {
	return que->rear == que->front ? 1 : 0;//같으면1 다르면 0
}
Queue que;
int visita[100][100] = { 0 };//죄수a
int visitb[100][100] = { 0 };//죄수b
int visitc[400][100][100] = { 0 };//출구
int bfs(short int jail[100][100], int xa, int ya, int xb, int yb, int e[400][2], int en, int h, int w) {//e는 출구
	for (int i = 0; i < 100; i++) {
		for (int c = 0; c < 100; c++) {
			visita[i][c] = 10000;
			visitb[i][c] = 10000;
			for (int q = 0; q < en; q++) {
				visitc[q][i][c] = 10000;
			}
		}
	}
	int x;
	int y;
	int cnt;
	initque(&que);//죄수a기준
	insertque(&que, xa, ya, 0);
	visita[ya][xa] = 0;
	while (!isempty(&que)) {//que가빌때까지
		peek(&que, &x, &y, &cnt);
		for (int c = 0; c < 4; c++) {
			int a = x + dx[c];//x좌표
			int b = y + dy[c];//y좌표
			if (a < 0 || a >= w || b < 0 || b >= h) {
				continue;
			}
			if (jail[b][a] == 1) {//벽
				continue;
			}
			else if (jail[b][a] == 2 && visita[b][a] > cnt+1) {//문
				insertque(&que, a, b, cnt + 1);
				visita[b][a] = cnt + 1;
				/*printf("%d", visita[b][a]);
				puts("문");*/
			}
			else if (visita[b][a] > cnt&&jail[b][a]!=2) {
				insertque(&que, a, b, cnt);
				visita[b][a] = cnt;
				/*printf("%d", visita[b][a]);
				puts("빈칸");*/
			}
		}
	}
	for (int d = 0; d < h; d++) {
		for (int v = 0; v < w; v++) {
			printf("%d ", visita[d][v]);
		}
		puts("");
	}
	getchar();
	initque(&que);//죄수b기준
	insertque(&que, xb, yb, 0);
	visitb[yb][xb] = 0;
	while (!isempty(&que)) {//que가빌때까지
		peek(&que, &x, &y, &cnt);
		for (int c = 0; c < 4; c++) {
			int a = x + dx[c];//x좌표
			int b = y + dy[c];//y좌표
			if (a < 0 || a >= w || b < 0 || b >= h) {
				continue;
			}
			if (jail[b][a] == 1) {//벽
				continue;
			}
			else if (jail[b][a] == 2 && visitb[b][a] > cnt+1) {//문
				insertque(&que, a, b, cnt + 1);
				visitb[b][a] = cnt + 1;
				/*printf("%d", visitb[b][a]);
				puts("문");*/
			}
			else if (visitb[b][a] > cnt && jail[b][a] != 2) {
				insertque(&que, a, b, cnt);
				visitb[b][a] = cnt;
				/*printf("%d", visitb[b][a]);
				puts("빈칸");*/
			}
		}
	}
	for (int d = 0; d < h; d++) {
		for (int v = 0; v < w; v++) {
			printf("%d ", visitb[d][v]);
		}
		puts("");
	}
	getchar();
	int min = 1000000;
	for (int i = 0; i < en; i++) {//출구기준
		x = e[i][0];
		y = e[i][1];
		cnt = 0;
		initque(&que);
		if (jail[y][x] == 2) {
			insertque(&que, x, y, 1);
			visitc[i][y][x] = 1;
		}
		else {
			insertque(&que, x, y, 0);
			visitc[i][y][x] = 0;
		}
		while (!isempty(&que)) {//que가빌때까지
			peek(&que, &x, &y, &cnt);
			for (int c = 0; c < 4; c++) {
				int a = x + dx[c];//x좌표
				int b = y + dy[c];//y좌표
				if (a < 0 || a >= w || b < 0 || b >= h) {
					continue;
				}
				if (jail[b][a] == 1) {//벽
					continue;
				}
				else if (jail[b][a] == 2&&visitc[i][b][a]>cnt+1) {//문
					insertque(&que, a, b, cnt+1);
					visitc[i][b][a] = cnt+1;
				}
				else if(visitc[i][b][a]>cnt && jail[b][a] != 2) {
					insertque(&que, a, b, cnt);
					visitc[i][b][a] = cnt;
				}
			}
		}
		/*for (int d = 0; d < h; d++) {
			for (int v = 0; v < w; v++) {
				printf("%d", visitc[i][d][v]);
			}
			puts("");
		}*/
		for (int q = 0; q < h; q++) {
			for (int p = 0; p < w; p++) {
				if (jail[q][p] == 1) {
					continue;
				}
				int k = visita[q][p] + visitb[q][p] + visitc[i][q][p];
				if (jail[q][p] == 2) {
					k = k - 2;
				}
				if (k < 0) { k = 0; }
				if (min > k) {
					min = k;
				}
			}
		}
	}
	for (int i = 0; i < en; i++) {
		for (int c = 0; c < en; c++) {
			if (i == c) { continue; }
			int k = visita[e[i][1]][e[i][0]] + visitb[e[c][1]][e[c][0]];
			if (min > k) { min = k; }
		}
	}
	return min;
}
int main() {
	int N;
	scanf_s("%d", &N);
	for (int ddd = 0; ddd < N; ddd++) {
		int xa=-1, ya=-1, xb, yb, e[400][2], en=0;
		int h, w;
		scanf_s("%d %d", &h, &w);
		getchar();
		short int jail[100][100];
		int count = 0;
		for (int i = 0; i < h; i++) {
			for (int c = 0; c < w; c++) {
				char k = getchar();
				if (k == '*') {
					jail[i][c] = 1;//벽
				}
				else if (k == '#') {
					jail[i][c] = 2;//문
				}
				else if (k == '$') {
					if (xa == -1) {
						jail[i][c] = 3;
						xa = c;
						ya = i;
					}
					else { 
						jail[i][c] = 3; 
						xb = c; 
						yb = i; }
				}
				else { jail[i][c] = 0; }
				if (i == 0 || i == h - 1 || c == 0 || c == w - 1) {//출구
					if (jail[i][c]!=1) {
						e[en][0] = c;//x
						e[en++][1] = i;//y
					}
				}
			}
			getchar();
		}
		int result = bfs(jail, xa, ya, xb, yb, e, en, h, w);
		printf("\n%d\n", result);
	}
}
/*디버그 목록
세 지점에서의 최소경로가 합류하는 경우 외 죄수들이 각각 출입구로 빠져나가는경우
bfs할때 visit값이 갱신예정값인 visit+1이 아닌 visit보다 클 때 탐색으로 해서 계산량폭주
문 여부를 검사할 때 &&로 하는바람에 추가 조건이 틀린 경우 동시에 문도 아닌거로 처리되어버려서 오류
a b를 안넣고 x y를 넣음
추가: 세 지점에서 최소경로 합류는 단 한지점에서 만나는것이므로 곧 공유하는 문숫자도
최대 한개뿐이다.
*/