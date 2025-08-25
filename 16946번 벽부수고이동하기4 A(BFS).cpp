#include<stdio.h>
#define MAX 100000
int map[1001][1001];
int visit[1001][1001];
int result[1001][1001];
int dx[4] = { -1, 1, 0, 0 };
int dy[4] = { 0, 0, -1, 1 };
typedef struct {
	int x;
	int y;
}Node;
Node cont[1000000];
typedef struct {
	Node data[MAX];
	int front;
	int rear;
}Que;
Que que;
void init() {
	que.front = 0;
	que.rear = 0;
}
void push(Node value) {
	que.data[que.rear] = value;
	que.rear = (que.rear + 1) % MAX;
}
void pop(Node* value) {
	*value = que.data[que.front];
	que.front = (que.front + 1) % MAX;
}
int isempty() {
	return que.front == que.rear;
}
int main() {
	int N, M;
	scanf_s("%d %d", &N, &M);
	for (int i = 0; i < N; i++) {
		for (int c = 0; c < M; c++) {
			scanf_s("%1d", &map[i][c]);
		}
	}
	Node value;
	for (int i = 0; i < N; i++) {
		for (int c = 0; c < M; c++) {
			if (map[i][c] == 0&&visit[i][c]==0) {
				Node temp = { c, i };
				init();
				push(temp);
				visit[temp.y][temp.x] = 1;
				int nc = 0;
				int count = 0;
				while (!isempty()) {
					pop(&value);
					count++;
					for (int d = 0; d < 4; d++) {
						int x = value.x + dx[d];
						int y = value.y + dy[d];
						if (x < 0 || x >= M || y < 0 || y >= N||visit[y][x]==1) { continue; }
						if (map[y][x] == 1&&visit[y][x]==0) {
							cont[nc].x = x;
							cont[nc++].y = y;
							visit[y][x] = 1;
							continue;
						}
						visit[y][x] = 1;
						temp.x = x;
						temp.y = y;
						push(temp);
					}
				}
				for (int d = 0; d < nc; d++) {
					result[cont[d].y][cont[d].x] += count;
					visit[cont[d].y][cont[d].x] = 0;
				}
			}
		}
	}
	for (int i = 0; i < N; i++) {
		for (int c = 0; c < M; c++) {
			printf("%d", (map[i][c] + result[i][c])%10);
		}
		puts("");
	}
}