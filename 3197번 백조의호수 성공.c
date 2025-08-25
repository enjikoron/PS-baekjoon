#include<stdio.h>
#include<string.h>
#define MAX 6000
typedef struct {
	int data[MAX][2];
	int front;
	int rear;
}Queue;
void init(Queue* q) {
	q->front = 0;
	q->rear = 0;
}
int isEmpty(Queue* q) {
	return q->front == q->rear;
}
int isfull(Queue* q) {
	return (q->rear + 1) % MAX == q->front;
}
void enqueue(Queue* q, int x, int y) {
	if (isfull(q)) {
		return;
	}
	q->rear = (q->rear + 1) % MAX;
	q->data[q->rear][0] = x;
	q->data[q->rear][1] = y;
}
void print(short int a[1500][1500], int R, int C) {
	puts("");
	for (int i = 0; i < R; i++) {
		for (int c = 0; c < C; c++) {
			if (a[i][c] == 0) {
				printf(".");
			}
			else if (a[i][c] == 1) {
				printf("X");
			}
			else { printf("M"); }
		}
		puts("");
	}
}
short int e[2250000][2];//0은 x 1은 y
int melt(short int a[1500][1500], short int d[2250000][2], int count, int R, int C, Queue *que) {
	printf("melt\n");
	int k = 0;
	for (int i = 0; i < count; i++) {
		int y = d[i][1];
		int x = d[i][0];
		a[y][x] = 0;
		if (x - 1 != -1 && a[y][x - 1] == 1) { a[y][x - 1] = 2; e[k][0] = x - 1; e[k++][1] = y; }//새로운 가장자리
		if (x + 1 != C && a[y][x + 1] == 1) { a[y][x + 1] = 2; e[k][0] = x + 1; e[k++][1] = y; }
		if (y + 1 != R && a[y + 1][x] == 1) { a[y + 1][x] = 2; e[k][0] = x; e[k++][1] = y + 1; }
		if (y - 1 != -1 && a[y - 1][x] == 1) { a[y - 1][x] = 2; e[k][0] = x; e[k++][1] = y - 1; }
	}
	for (int i = 0; i < k; i++) {
		d[i][0] = e[i][0];
		d[i][1] = e[i][1];
	}
	return k;
}
int visit[1500][1500] = { 0 };
Queue que;//큐를 만들고 방문할 
int search(short int a[1500][1500], int R, int C, int x2, int y2) {
	printf("search\n");
	print(a, R, C);
	int x, y;
	int k = 0;
	while (!isEmpty(&que)) {
		x = que.data[(que.front+1)% MAX][0];
		y = que.data[(que.front + 1) % MAX][1];
		printf("X:%d Y:%d \n", x, y);
		que.front = (que.front + 1) % MAX;
		if (x == x2 && y == y2) { return 1; }
		if (x != 0 && visit[y][x-1]!=1) {
			if (a[y][x - 1] != 1) {
				visit[y][x - 1] = 1;
				que.rear = (que.rear + 1) % MAX;
				que.data[que.rear][0] = x - 1;
				que.data[que.rear][1] = y;
			}
			else {
				visit[y][x - 1] = 1;
				e[k][0] = x - 1;
				e[k++][1] = y;
			}
		}
		if (x != C-1 && visit[y][x + 1] != 1) {
			if (a[y][x + 1] != 1) {
				visit[y][x + 1] = 1;
				que.rear = (que.rear + 1) % MAX;
				que.data[que.rear][0] = x + 1;
				que.data[que.rear][1] = y;
			}
			else {
				visit[y][x + 1] = 1;
				e[k][0] = x + 1;
				e[k++][1] = y;
			}
		}
		if (y != 0 && visit[y-1][x] != 1) {
			if (a[y-1][x] != 1) {
				visit[y-1][x] = 1;
				que.rear = (que.rear + 1) % MAX;
				que.data[que.rear][0] = x;
				que.data[que.rear][1] = y-1;
			}
			else {
				visit[y-1][x] = 1;
				e[k][0] = x;
				e[k++][1] = y-1;
			}
		}
		if (y != R-1 && visit[y+1][x] != 1) {
			if (a[y+1][x] != 1) {
				visit[y+1][x] = 1;
				que.rear = (que.rear + 1) % MAX;
				que.data[que.rear][0] = x;
				que.data[que.rear][1] = y+1;
			}
			else {
				visit[y+1][x] = 1;
				e[k][0] = x;
				e[k++][1] = y+1;
			}
		}
	}
	for (int i = 0; i < k; i++) {
		printf("new que: x %d y %d \n", e[i][0], e[i][1]);
		enqueue(&que, e[i][0], e[i][1]);
	}
	return 0;
}
short int a[1500][1500] = { 0 };
short int d[2250000][2] = { 0 };
short int b[1500][1500] = { 0 };
int main() {
	int R, C;
	scanf_s("%d %d", &R, &C);
	getchar();
	int x1 = -1, y1 = -1, x2 = -1, y2 = -1;
	for (int i = 0; i < R; i++) {
		for (int c = 0; c < C; c++) {
			char k = getchar();
			if (k == 'X') {
				a[i][c] = 1;
				if (c - 1 != -1 && a[i][c - 1] != 1) { a[i][c - 1] = 2; }//가장자리형성
				if (c + 1 != C && a[i][c + 1] != 1) { a[i][c + 1] = 2; }
				if (i + 1 != R && a[i + 1][c] != 1) { a[i + 1][c] = 2; }
				if (i - 1 != -1 && a[i - 1][c] != 1) { a[i - 1][c] = 2; }
			}
			else if (k == 'L') {
				if (x1 == -1) { x1 = c; y1 = i; }
				else { x2 = c; y2 = i; }
			}
		}
		getchar();
	}
	print(a, R, C);
	int count = 0;
	for (int i = 0; i < R; i++) {
		for (int c = 0; c < C; c++) {
			if (a[i][c] == 2) {
				d[count][0] = c;//x
				d[count++][1] = i;//y
			}
		}
	}
	init(&que);
	enqueue(&que, x1, y1);
	visit[y1][x1] = 1;
	int result = 0;
	while (search(a, R, C, x2, y2) == 0) {
		printf("fdfdfdf");
		count = melt(a, d, count, R, C, &que);
		result++;
	}
	printf("%d", result);
}
//디버깅: x, y혼동 memcpy

	/*if (x1 - 1 != -1 && b[y1][x1 - 1] != 1) { k = search(b, R, C, x1 - 1, y1, x2, y2); if (k == 1) { return 1; } }
	if (x1 + 1 != C && b[y1][x1 + 1] != 1) { k = search(b, R, C, x1 + 1, y1, x2, y2); if (k == 1) { return 1; } }
	if (y1 + 1 != R && b[y1 + 1][x1] != 1) { k = search(b, R, C, x1, y1 + 1, x2, y2); if (k == 1) { return 1; } }
	if (y1 - 1 != -1 && b[y1 - 1][x1] != 1) { k = search(b, R, C, x1, y1 - 1, x2, y2); if (k == 1) { return 1; } }*/