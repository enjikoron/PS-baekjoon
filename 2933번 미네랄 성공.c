#include<stdio.h>
#define MAX 15000
typedef struct {
	int data[MAX][2];
	int first;
	int rear;
}Queue;
void initque(Queue* que) {
	que->rear = 0;
	que->first = que->rear;
}
void inqueue(Queue* que, int x, int y) {
	que->data[que->rear][0] = x;
	que->data[que->rear][1] = y;
	que->rear = (que->rear + 1) % MAX;
}
void peek(Queue* que, int *x, int *y) {
	*x = que->data[que->first][0];
	*y = que->data[que->first][1];
	que->first = (que->first + 1) % MAX;
}
int isblank(Queue* que) {
	return que->first == que->rear ? 1 : 0;
}
void bfs(short int cave[100][100], int x, int y, int C, int R, int cluster1[10000][2], int *n1) {
	printf("bfs\n");
	short int visit[100][100] = { 0 };
	Queue que1;
	initque(&que1);
	int a, b;
	int k = -1;
	*n1 = 0;
	if (x != C - 1 && cave[y][x + 1] == 1) { inqueue(&que1, x + 1, y); }
	else { k = 1; }
	while (!isblank(&que1)) {
		peek(&que1, &a, &b);//a: x b: y
		printf("a: %d b: %d\n", a, b);
		cluster1[*n1][0] = a;
		cluster1[(*n1)++][1] = b;
		if (b == R - 1) { *n1 = 0; k = 1; break; }
		if (a != 0 && cave[b][a - 1] == 1&&visit[b][a-1]!=1) {
			visit[b][a - 1] = 1;
			inqueue(&que1, a-1, b);
		}
		if (a != C-1 && cave[b][a + 1] == 1 && visit[b][a + 1] != 1) {
			visit[b][a + 1] = 1;
			inqueue(&que1, a+1, b);
		}
		if (b != 0 && cave[b-1][a] == 1 && visit[b-1][a] != 1) {
			visit[b-1][a] = 1;
			inqueue(&que1, a, b-1);
		}
		if (b != R-1 && cave[b+1][a] == 1 && visit[b+1][a] != 1) {
			visit[b+1][a] = 1;
			inqueue(&que1, a, b+1);
		}
	}
	if (k == 1) {
		*n1 = 0;
		k = -1;
		initque(&que1);
		if (x != 0 && cave[y][x - 1] == 1) { inqueue(&que1, x - 1, y); }
		else { k = 1; }
		while (!isblank(&que1)) {
			peek(&que1, &a, &b);//a: x b: y
			printf("a: %d b: %d\n", a, b);
			cluster1[*n1][0] = a;
			cluster1[(*n1)++][1] = b;
			if (b == R - 1) { *n1 = 0; k = 1; break; }
			if (a != 0 && cave[b][a - 1] == 1 && visit[b][a - 1] != 2) {
				visit[b][a - 1] = 2;
				inqueue(&que1, a - 1, b);
			}
			if (a != C - 1 && cave[b][a + 1] == 1 && visit[b][a + 1] != 2) {
				visit[b][a + 1] = 2;
				inqueue(&que1, a + 1, b);
			}
			if (b != 0 && cave[b - 1][a] == 1 && visit[b - 1][a] != 2) {
				visit[b - 1][a] = 2;
				inqueue(&que1, a, b - 1);
			}
			if (b != R - 1 && cave[b + 1][a] == 1 && visit[b + 1][a] != 2) {
				visit[b + 1][a] = 2;
				inqueue(&que1, a, b + 1);
			}
		}
	}
	if (k == 1) {
		*n1 = 0;
		k = -1;
		initque(&que1);
		if (y != 0 && cave[y-1][x] == 1) { inqueue(&que1, x, y-1); }
		else { k = 1; }
		while (!isblank(&que1)) {
			peek(&que1, &a, &b);//a: x b: y
			printf("a: %d b: %d\n", a, b);
			cluster1[*n1][0] = a;
			cluster1[(*n1)++][1] = b;
			if (b == R - 1) { *n1 = 0; k = 1; break; }
			if (a != 0 && cave[b][a - 1] == 1 && visit[b][a - 1] != 3) {
				visit[b][a - 1] = 3;
				inqueue(&que1, a - 1, b);
			}
			if (a != C - 1 && cave[b][a + 1] == 1 && visit[b][a + 1] != 3) {
				visit[b][a + 1] = 3;
				inqueue(&que1, a + 1, b);
			}
			if (b != 0 && cave[b - 1][a] == 1 && visit[b - 1][a] != 3) {
				visit[b - 1][a] = 3;
				inqueue(&que1, a, b - 1);
			}
			if (b != R - 1 && cave[b + 1][a] == 1 && visit[b + 1][a] != 3) {
				visit[b + 1][a] = 3;
				inqueue(&que1, a, b + 1);
			}
		}
	}
	if (k == 1) {
		*n1 = 0;
		k = -1;
		initque(&que1);
		if (y != R-1 && cave[y+1][x] == 1) { inqueue(&que1, x, y+1); }
		else { k = 1; }
		while (!isblank(&que1)) {
			peek(&que1, &a, &b);//a: x b: y
			printf("a: %d b: %d\n", a, b);
			cluster1[*n1][0] = a;
			cluster1[(*n1)++][1] = b;
			if (b == R - 1) { *n1 = 0; k = 1; break; }
			if (a != 0 && cave[b][a - 1] == 1 && visit[b][a - 1] != 4) {
				visit[b][a - 1] = 4;
				inqueue(&que1, a - 1, b);
			}
			if (a != C - 1 && cave[b][a + 1] == 1 && visit[b][a + 1] != 4) {
				visit[b][a + 1] = 4;
				inqueue(&que1, a + 1, b);
			}
			if (b != 0 && cave[b - 1][a] == 1 && visit[b - 1][a] != 4) {
				visit[b - 1][a] = 4;
				inqueue(&que1, a, b - 1);
			}
			if (b != R - 1 && cave[b + 1][a] == 1 && visit[b + 1][a] != 4) {
				visit[b + 1][a] = 4;
				inqueue(&que1, a, b + 1);
			}
		}
	}
}
void fall(short int cave[100][100], int cluster1[10000][2], int n1, int C, int R) {
	puts("fall");
	//y가 가장 큰 좌표를 모아야함
	int count1=0;
	int list1[10000][2];
	int min = 1000;
	printf("cluster:\n");
	for (int i = 0; i < n1; i++) {
		printf("I: x is %d y is %d\n", cluster1[i][0], cluster1[i][1]);
	}
	if (n1 != 0) { 
		for (int i = 0; i < n1; i++) {
			if(cluster1[i][1]!=R-1&&cave[cluster1[i][1]+1][cluster1[i][0]]==0){//바로 아래칸 공백
				list1[count1][0] = cluster1[i][0];
				list1[count1++][1] = cluster1[i][1];
			}
		}
		for (int i = 0; i < n1; i++) {
			cave[cluster1[i][1]][cluster1[i][0]] = 0;
		}
		for (int i = 0; i < count1; i++) {
			int x = list1[i][0];
			int y = list1[i][1];
			int count = 0;
			while (1) {
				if (y == R - 1||cave[y+1][x] == 1) {
					break;
				}
				y++;
				count++;
			}
			if (min > count) { min = count; }
		}
		for (int i = 0; i < n1; i++) {
			cave[cluster1[i][1] + min][cluster1[i][0]] = 1;
		}
	}
}
void throw(int i, int t[100], short int cave[100][100], int C, int R){
	int cluster1[10000][2] = {0};
	int n1 = 0;
	if (i % 2 == 0) {//왼쪽에서던짐
		int h = R-t[i];
		for (int q = 0; q < C; q++) {
			if (cave[h][q] == 1) {
				cave[h][q] = 0;
				bfs(cave, q, h, C, R, cluster1, &n1);//클러스터 형성, n-1이 클러스터의 끝번호
				break;
			}
			else if (q == C - 1) { return; }
		}
		fall(cave, cluster1, n1, C, R);
	}
	else {
		int h = R - t[i];
		for (int q = C-1; q >=0; q--) {
			if (cave[h][q] == 1) {
				cave[h][q] = 0;
				bfs(cave, q, h, C, R, cluster1, &n1);//클러스터 형성, n-1이 클러스터의 끝번호
				break;
			}
			if (q == 0) { return; }
		}
		fall(cave, cluster1, n1, C, R);
	}
}
int main() {
	int R, C;
	scanf_s("%d %d", &R, &C);
	/*getchar();*/
	R = 100; C = 100;
	short int cave[100][100] = { 0 };
	for (int i = 0; i < R; i++) {
		for (int c = 0; c < C; c++) {
			char k;
			k = 'x';
			if (k == 'x') {
				cave[i][c] = 1;
			}
		}
		/*getchar();*/
	}
	int N;
	scanf_s("%d", &N);
	int t[100];
	for (int i = 0; i < N; i++) {
		scanf_s("%d", &t[i]);
	}
	for (int i = 0; i < N; i++) {
		throw(i, t, cave, C, R);
	}
	for (int i = 0; i < R; i++) {
		for (int c = 0; c < C; c++) {
			if (cave[i][c] == 0) {
				printf(".");
			}
			else { printf("x"); }
		}
		puts("");
	}
}
//디버깅: visit 초기화 안해서 생긴문제, 조건을 잘못이해하고 제일아랫쪽바닥만봄(바닥아니여도걸릴수있음)