#include<stdio.h>
#define INF 10000000
#define MAX 100000
int dx[4] = { 1, -1, 0, 0 };//0은 오른쪽 1은 왼쪽 2는 아랫쪽 3은 윗쪽
int dy[4] = { 0, 0, 1, -1 };
int nd(int dir, int mir) {
	if (dir == 0) {
		if (mir == 0) {
			return 3;
		}
		else { return 2; }
	}
	if (dir == 1) {
		if (mir == 0) {
			return 2;
		}
		else { return 3; }
	}
	if (dir == 2) {
		if (mir == 0) {
			return 1;
		}
		else {return 0; }
	}
	if (dir == 3) {
		if (mir == 0) {
			return 0;
		}
		else { return 1; }
	}
}
typedef struct {
	int x, y, dir, cnt;
}Node;
typedef struct {
	Node node[MAX];
	int head;
	int tail;
}Deq;
Deq deq;
void initdeq() {
	deq.head = deq.tail = 0;
}
void pushfront(Node value) {
	deq.head = (deq.head - 1 + MAX) % MAX;
	deq.node[deq.head] = value;
}
void pushtail(Node value) {
	deq.node[deq.tail] = value;
	deq.tail = (deq.tail + 1) % MAX;
}
void pop(Node* value) {
	*value = deq.node[deq.head];
	deq.head = (deq.head + 1) % MAX;
}
int isempty() {
	return deq.head == deq.tail;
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
	Node value;
	initdeq();
	for (int i = 0; i < 4; i++) { pushfront((Node) { x, y, i, 0 }); }
	int visit[50][50][4];
	for (int i = 0; i < 50; i++) {
		for (int c = 0; c < 50; c++) {
			visit[i][c][0] = INF;
			visit[i][c][1] = INF;
			visit[i][c][2] = INF;
			visit[i][c][3] = INF;
		}
	}
	while (!isempty()) {
		pop(&value);
		int dir = value.dir;
		int nx = value.x + dx[dir];
		int ny = value.y + dy[dir];
		if (nx < 0 || nx >= N || ny < 0 || ny >= N) { continue; }
		if (home[ny][nx] == 1) { continue; }
		if (home[ny][nx] == 2) { printf("%d", value.cnt); break; }
		if (visit[ny][nx][dir] <= value.cnt) { continue; }
		if (home[ny][nx] == 0) { pushfront((Node) { nx, ny, dir, value.cnt }); continue; }
		visit[ny][nx][dir] = value.cnt;
		int dir1 = nd(dir, 0);
		int dir2 = nd(dir, 1);
		pushfront((Node) { nx, ny, dir, value.cnt });
		pushtail((Node) { nx, ny, dir1, value.cnt + 1 });
		pushtail((Node) { nx, ny, dir2, value.cnt + 1 });
	}
}