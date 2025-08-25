#include<stdio.h>
#define INT 100000000
#define MAX 20000
typedef struct {
	int start[MAX];//지점
	int dist[MAX];//거리
	int cross[MAX];
	int front;
	int rear;
}QUE;
QUE que;
int road[2001][2001];
void inique(QUE* que) {
	que->front = 0;
	que->rear = 0;
}
void enque(QUE* que, int loc, int dis, int cross) {
	que->start[que->rear] = loc;
	que->dist[que->rear] = dis;
	que->cross[que->rear] = cross;
	que->rear = (que->rear + 1) % MAX;
}
void peek(QUE* que, int* loc, int* dis, int* cross) {
	*loc = que->start[que->front];
	*dis = que->dist[que->front];
	*cross = que->cross[que->front];
	que->front = (que->front + 1) % MAX;
}
int isblank(QUE* que) {
	return que->front == que->rear ? 1 : 0;//비면 1
}
int main() {
	int T;
	scanf_s("%d", &T);
	for (int test = 0; test < T; test++) {
		int n, m, t;
		scanf_s("%d %d %d", &n, &m, &t);
		int s, g, h;
		scanf_s("%d %d %d", &s, &g, &h);
		for (int i = 0; i < 2001; i++) {
			for (int c = 0; c < 2001; c++) {
				road[i][c] = INT;
			}
		}
		for (int i = 0; i < m; i++) {
			int a, b, d;
			scanf_s("%d %d %d", &a, &b, &d);
			road[a][b] = d;
			road[b][a] = d;
		}
		int cost[2001][2];
		for (int i = 0; i < 2001; i++) {
			cost[i][0] = INT;
			cost[i][1] = INT;
		}
		cost[s][0] = 0;
		int aim[2001] = { 0 };
		for (int i = 0; i < t; i++) {
			int a;
			scanf_s("%d", &a);
			aim[a] = 1;
		}
		inique(&que);
		enque(&que, s, 0, 0);
		int loc, dis, cross;
		while (!isblank(&que)) {
			peek(&que, &loc, &dis, &cross);
			for (int i = 1; i < 2001; i++) {
				if (road[loc][i] == INT) { continue; }
				int cur=0;
				if (cross == 1 || (i == h && loc == g) || (i == g && loc == h)) {
					cur = 1;
				}
				if (cost[i][cur] > dis + road[loc][i]) {
					cost[i][cur] = dis + road[loc][i];
					enque(&que, i, cost[i][cur], cur);
				}
			}
		}
		for (int i = 0; i < 2001; i++) {
			if (aim[i] == 1&&cost[i][1]<=cost[i][0]&&cost[i][1]!=INT) {
				printf("%d ", i);
			}
		}
		puts("");
	}
}
/*디버그
도로를 지난 경우와 도로를 안지난 경우를 나누지 않고 동시에 다루니 어디선가 오류가 생겨서 testcase에선 반례는 안나왔지만 방대해지면 뭔가 꼬여서 진행이 안되는것 같았다.
마지막 출력할때 지난경우가 안지난경우 이하일때로 해놔서 둘다 INT인 경우도 출력이 되었었음*/