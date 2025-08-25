#include<stdio.h>
#define P 500
#define MAX 10000
typedef struct {//모두 0이면 아무데도 이어져있지않다(아무것도없음)
	int yp;//1이면 이 지점에서 y+!인지점으로 이어져있다.
	int xp;
	int ym;
	int xm;
}Map;
Map map[1001][1001];//실제 x, y에 500씩 더해서 다루기
int spot[1001][1001];//점이 찍힌곳중 아직 방문하지않은곳 저장, 접근한적있으면 지운다.
typedef struct {
	int x;
	int y;
}Node;
typedef struct {
	Node data[MAX];
	int front;
	int rear;
}Que;
Que que;
void initque() {
	que.front = que.rear = 0;
}
void pop(Node* value) {
	*value = que.data[que.front];
	que.front = (que.front + 1) % MAX;
}
void push(Node value) {
	que.data[que.rear] = value;
	que.rear = (que.rear + 1) % MAX;
}
int isempty() {
	return que.front == que.rear;
}
void bfs() {
	Node value;
	initque();
	while (!isempty()) {
		pop(&value);
		if (spot[value.y][value.x] == 0) { continue; }
		spot[value.y][value.x] = 0;
		if (map[value.y][value.x].yp == 1 && spot[value.y + 1 ][value.x] == 1 )push((Node) { value.x, value.y + 1 });
		if (map[value.y][value.x].ym == 1 && spot[value.y - 1][value.x] == 1)push((Node) { value.x, value.y - 1 });
		if (map[value.y][value.x].xp == 1 && spot[value.y][value.x + 1] == 1)push((Node) { value.x+1, value.y });
		if (map[value.y][value.x].xm == 1 && spot[value.y][value.x - 1 ] == 1)push((Node) { value.x-1, value.y });
	}
}

int main() {
	int N;
	int PU = 0;
	scanf_s("%d", &N);
	for (int i = 0; i < N; i++) {
		int x1, y1, x2, y2;
		scanf_s("%d %d %d %d", &x1, &y1, &x2, &y2);
		x1 += P;
		x2 += P;
		y1 += P;
		y2 += P;
		map[y1][x1].xp = 1;
		map[y1][x1].yp = 1;
		map[y2][x1].xp = 1;
		map[y2][x1].ym = 1;
		map[y1][x2].xm = 1;
		map[y1][x2].yp = 1;
		map[y2][x2].xm = 1;
		map[y2][x2].ym = 1;
		for (int x = x1+1 ; x < x2; x++) {
			map[y1][x].xp = 1;
			map[y1][x].xm = 1;
			map[y2][x].xp = 1;
			map[y2][x].xm = 1;
			spot[y2][x] = 1;
			spot[y1][x] = 1;
		}
		for (int y = y1 + 1; y < y2; y++) {
			map[y][x1].yp = 1;
			map[y][x1].ym = 1;
			map[y][x2].yp = 1;
			map[y][x2].ym = 1;
			spot[y][x1] = 1;
			spot[y][x2] = 1;
		}
		spot[y1][x1] = 1;
		spot[y1][x2] = 1;
		spot[y2][x1] = 1;
		spot[y2][x2] = 1;
	}
	if (spot[P][P]==1) {
		push((Node) { 500, 500 });
		bfs();
	}
	for (int r = 0; r < 1001; r++) {
		for (int c = 0; c < 1001; c++) {
			if (spot[r][c] == 1) {
				//printf("%d %d\n", c, r);
				PU++; 
				push((Node) { c, r });
				bfs();
			}
		}
	}
	printf("%d", PU);
}
//더나은방법:
//두 사가곃잉 서로 연결되어있는지 보려면
//다른 사각형의 점이 사각형의 범위내에 있는지 검사해보면된다.
/*if (r1.x1 > r2.x2 || r1.x2 < r2.x1 || r1.y1 > r2.y2 || r1.y2 < r2.y1) {
return false; // 만나지 않음
	}
	return true; // 만남*/
//방문안한 사각형 선택->횟수증가->사각형에인접한사각형들을 사각형전부순회하면서 찾기->방문처리->다음 미방문사각형찾기
