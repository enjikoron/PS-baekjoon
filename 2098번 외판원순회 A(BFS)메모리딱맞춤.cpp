#include<stdio.h>
#define INF 100000000
#define MAX 10100000
int biton(int value, int pos) {
	return value | (1 << (pos));
}
int bitoff(int value, int pos) {
	return value | ~(1 << (pos));
}
int isbit(int value, int pos) {
	return (value & (1 << (pos))) != 0;
}
typedef struct {
	int from;
	int cost;
	int visit;
}Node;
typedef struct {
	Node data[MAX];
	int front;
	int rear;
}Que;
Que que;
void init() {
	que.front = que.rear = 0;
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
int W[17][17];
int dp[131072][16];
int main() {
	int N;
	scanf("%d", &N);
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			scanf("%d", &W[i][j]);
		}
	}
	Node value;
	Node temp;
	temp.from = 0;
	temp.cost = 0;
	temp.visit = biton(0, 0);
	int full = 0;
	for (int i = 0; i < N; i++) {
		full = biton(full, i);
	}
	for (int i = 0; i < 131072; i++) {
		for (int c = 0; c < N; c++) {
			dp[i][c] = INF;
		}
	}
	push(temp);
	int result = INF;
	while (!isempty()) {
		pop(&value);
		//printf("%d %d bit", value.from, value.cost);
		//for (int i = 0; i < N; i++) {
		//	if (isbit(value.visit, i))printf(" %d", i);
		//}
		//puts("");
		if (dp[value.visit][value.from] < value.cost) { continue; }
		dp[value.visit][value.from] = value.cost;
		if (value.visit == full) {
			if (result > value.cost + W[value.from][0] && W[value.from][0] != 0) {
				result = value.cost + W[value.from][0];
			}
			continue;
		}
		for (int i = 0; i < N; i++) {
			if (W[value.from][i] == 0) { continue; }
			if (isbit(value.visit, i)) { continue; }
			temp.from = i;
			temp.cost = value.cost + W[value.from][i];
			temp.visit = biton(value.visit, i);
			if (dp[temp.visit][temp.from] < temp.cost) { continue; }
			dp[temp.visit][temp.from] = temp.cost;
			push(temp);
		}
	}
	printf("%d", result);
}