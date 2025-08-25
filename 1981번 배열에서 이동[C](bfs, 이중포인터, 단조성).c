#include<stdio.h>
#define MAX 100000
#define INF 100000000
typedef struct {
	int data[MAX][2];
	int front;
	int rear;
}QUE;
QUE que;
int dx[4] = { 0, 0, 1, -1 };
int dy[4] = { 1,-1, 0, 0 };
void initque(QUE* que) {
	que->front = 0;
	que->rear = 0;
}
void enque(QUE* que, int x, int y) {
	que->data[que->rear][0] = x;
	que->data[que->rear][1] = y;

	que->rear = (que->rear + 1) % MAX;
}
void peek(QUE* que, int* x, int* y) {
	*x = que->data[que->front][0];
	*y = que->data[que->front][1];

	que->front = (que->front + 1) % MAX;
}
int isblank(QUE* que) {
	return que->front == que->rear ? 1 : 0;//비면 1
}

int main() {
	int n;
	scanf_s("%d", &n);
	int array[100][100];
	int number[201] = { 0 };
	for (int i = 0; i < n; i++) {
		for (int c = 0; c < n; c++) {
			scanf_s("%d", &array[i][c]);
			number[array[i][c]] = 1;
		}
	}
	int count = 0;
	int num_list[201] = { 0 };
	for (int i = 0; i < 201; i++) {
		if (number[i] == 1) {
			num_list[count++] = i;//숫자리스트
		}
	}
	int result = INF;
	int left = 0;
	int right = 0;
	int visit[100][100] = { 0 };
	int visit_count = 1;
	while (1) {
		if (right == count) { break; }
		int max = num_list[right];
		int min = num_list[left];
		int op = 0;
		if (max<array[0][0] || min>array[0][0]) { right++;  continue; }
		if (max<array[n - 1][n - 1] || min>array[n - 1][n - 1]) { right++;  continue; }
		initque(&que);
		enque(&que, 0, 0);
		int X, Y;
		while (!isblank(&que)) {
			peek(&que, &X, &Y);
			for (int d = 0; d < 4; d++) {
				int x = X + dx[d];
				int y = Y + dy[d];
				if (x < 0 || x >= n || y < 0 || y >= n || visit[y][x] == visit_count) {
					continue;
				}
				if (array[y][x] > max || array[y][x] < min) {
					continue;
				}
				visit[y][x] = visit_count;
				enque(&que, x, y);
			}
			if (visit[n - 1][n - 1] == visit_count) { op = 1; break; }
		}
		if (op == 0) {
			right++;
		}
		else {
			if (result > max - min) {
				result = max - min;
			}
			left++;
		}
		visit_count++;
	}
	printf("%d", result);
}
/*디버그
단조성, 투포인터, bfs를 사용하는 문제
단조성: 만약 어떤 범위가 된다면 그 범위를 넓혀도 여전히 가능하고 안되면 좁혀도 안됨.
최대, 최소 잡아놓고 bfs를 건다. 만약에 끝까지 도달되면 오른쪽으로 범위를 좁힌다. 안될때까지
안되면 범위를 늘린다. 오른쪽으로
범위를 제한하고 bfs를 한다는건 떠올렸으나 그 이후 bfs할때 계산량이 너무많아질것을 우려하기도 했고 방문처리를 어떻게 해야할지도 고민했었는데
생각보다 계산량이 많지도 않았고 범위를 제한한다음 최대 최솟값 다 따라가면서 기록하면서 하기보다 이렇게 범위를 체계적으로 움직이면서 범위간격의 최소를 구한다면
되는문제였음.*/