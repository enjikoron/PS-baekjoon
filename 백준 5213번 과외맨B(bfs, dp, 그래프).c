#include<stdio.h>
#define INF 100000000
#define MAX 500000
typedef struct {
	int x, y;
	int cost;
}Node;
typedef struct {
	Node data[MAX];
	int front;
	int rear;
}Que; Que que;
typedef struct {
	int left_num;
	int right_num;
}Tile;
Tile tile[500][500];
Node visited_tile[500][500];
int result[1000000];
int N;
void initque() {
	que.front = que.rear = 0;
}
void push(Node value) {
	que.data[que.rear] = value;
	que.rear++; if (que.rear >= MAX)que.rear -= MAX;
}
Node pop() {
	Node result = que.data[que.front];
	que.front++; if (que.front >= MAX)que.front -= MAX;
	return result;
}
int isempty() {
	return que.front == que.rear;
}
int num_convert[500][500];
int main() {
	scanf_s("%d", &N);
	int count = 1;
	for (int i = 0; i < N; i++) {
		int even = (i & 1);
		for (int k = 0; k < N-even; k++) {
			scanf_s("%d %d", &tile[i][k].left_num, &tile[i][k].right_num);
			num_convert[i][k] = count++;
		}
	}
	Node value;
	initque();
	push((Node) { 0, 0 , 1});
	for (int i = 0; i < 500; i++) {
		for (int j = 0; j < 500; j++) {
			visited_tile[i][j].cost = INF;
			visited_tile[i][j].x = -1;
			visited_tile[i][j].y = -1;
		}
	}
	visited_tile[0][0].cost = 1;
	int max = 1;
	while (!isempty()) {
		value = pop();
		//printf("%d %d %d\n", value.x, value.y, value.cost);
		if (max < num_convert[value.y][value.x])max = num_convert[value.y][value.x];
		int even = (value.y & 1);
		int odd = 1 - even;
		int left = tile[value.y][value.x].left_num;
		int right = tile[value.y][value.x].right_num;
		int x = value.x; int y = value.y; int cost = value.cost;
		if (x - 1 >= 0 && tile[y][x - 1].right_num == left && visited_tile[y][x - 1].cost > cost + 1) {
			visited_tile[y][x - 1].cost = cost + 1;
			visited_tile[y][x - 1].x = x;
			visited_tile[y][x - 1].y = y;
			push((Node) { x - 1, y, cost + 1 });
		}
		if (x + 1 < N-even && tile[y][x + 1].left_num == right && visited_tile[y][x + 1].cost > cost + 1) {
			visited_tile[y][x + 1].cost = cost + 1;
			visited_tile[y][x + 1].x = x;
			visited_tile[y][x + 1].y = y;
			push((Node) { x + 1, y, cost + 1 });
		}
		if (y - 1 >= 0 && x - odd >= 0 && tile[y - 1][x - odd].right_num == left && visited_tile[y - 1][x - odd].cost > cost + 1) {
			visited_tile[y - 1][x - odd].cost = cost + 1;
			visited_tile[y - 1][x - odd].x = x;
			visited_tile[y - 1][x - odd].y = y;
			push((Node) { x - odd, y - 1, cost + 1 });
		}
		if (y - 1 >= 0 && x + even < N && tile[y - 1][x + even].left_num == right && visited_tile[y - 1][x + even].cost > cost + 1) {
			visited_tile[y - 1][x + even].cost = cost + 1;
			visited_tile[y - 1][x + even].x = x;
			visited_tile[y - 1][x + even].y = y;
			push((Node) { x + even, y - 1, cost + 1 });
		}
		if (y + 1 < N && x - odd >= 0 && tile[y + 1][x - odd].right_num == left && visited_tile[y + 1][x - odd].cost > cost + 1) {
			visited_tile[y + 1][x - odd].cost = cost + 1;
			visited_tile[y + 1][x - odd].x = x;
			visited_tile[y + 1][x - odd].y = y;
			push((Node) { x - odd, y + 1, cost + 1 });
		}
		if (y + 1 < N && x + even < N && tile[y + 1][x + even].left_num == right && visited_tile[y + 1][x + even].cost > cost + 1) {
			visited_tile[y + 1][x + even].cost = cost + 1;
			visited_tile[y + 1][x + even].x = x;
			visited_tile[y + 1][x + even].y = y;
			push((Node) { x + even, y + 1, cost + 1 });
		}
	}
	int x = 0; int y = 0;
	for (int i = 0; i < N; i++) {
		int even = (i & 1);
		for (int k = 0; k < N - even; k++) {
			if (max == num_convert[i][k]) {
				y = i;
				x = k;
				break;
			}
		}
	}
	printf("%d\n", visited_tile[y][x].cost);
	count = 0;
	int next_x = x;
	int next_y = y;
	while (next_x != -1) {
		result[count++] = num_convert[next_y][next_x];
		int temp = next_x;
		next_x = visited_tile[next_y][next_x].x;
		next_y = visited_tile[next_y][temp].y;
	}
	for (int i = count - 1; i >= 0; i--) {
		printf("%d ", result[i]);
	}
	/*puts("-----------");
	for (int i = 0; i < N; i++) {
		int even = (i & 1);
		if (even)printf("  ");
		for (int k = 0; k < N - even; k++) {
			printf("%d %d ", tile[i][k].left_num, tile[i][k].right_num);
		}
		puts("");
	}*/
}
/*디버그:
다음 갈수있는 타일을 볼 때 배열 범위 검사를 할 때 다음 타일의 기준이 아닌 현재 타일 기준으로 검사함(짝수번째 행에서 홀수번째 행으로 넘어갈 때
홀수번째 항 기준으로(x범위 <N) 해야 함에도 짝수번째 기준( <N-1)로 했음.*/