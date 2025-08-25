#include<stdio.h>
#define INF 100000000
#define MAX 1000000
typedef struct {
	int data[MAX];
	int cross[MAX];
	int rear;
	int front;
}QUE;
QUE que;
void initque(QUE* que) {
	que->rear = 0;
	que->front = 0;
}
void enque(QUE* que, int x, int cross) {
	que->data[que->rear] = x;
	que->cross[que->rear] = cross;
	que->rear = (que->rear + 1) % MAX;
}
void peek(QUE* que, int* x, int* cross) {
	*x = que->data[que->front];
	*cross = que->cross[que->front];
	que->front = (que->front + 1) % MAX;
}
int isempty(QUE* que) {
	return que->rear == que->front ? 1 : 0;
}
int main() {
	int N, M;
	scanf_s("%d %d", &N, &M);
	int bus[501][501];
	for (int i = 0; i <= 500; i++) {
		for (int c = 0; c <= 500; c++) {
			bus[i][c] = INF;
		}
	}
	for (int i = 0; i < M; i++) {
		int a, b, c;
		scanf_s("%d %d %d", &a, &b, &c);
		if (bus[a][b] > c) { bus[a][b] = c; }
	}
	int cost[501];
	for (int i = 0; i < 501; i++) {
		cost[i] = INF;
	}
	cost[1] = 0;
	initque(&que);
	enque(&que, 1, 0);
	int X;
	int cross;
	while (!isempty(&que)) {
		peek(&que, &X, &cross);
		for (int i = 1; i <= N; i++) {
			if (bus[X][i] == INF) { continue; }
			if (cost[i] <= cost[X] + bus[X][i]) { continue; }
			cost[i] = cost[X] + bus[X][i];
			if (cross == N) { puts("-1"); return 0; }
			enque(&que, i, cross + 1);
		}
	}
	for (int i = 2; i <= N; i++) {
		if (cost[i] == INF) { puts("-1"); }
		else { printf("%d\n", cost[i]); }
	}
}