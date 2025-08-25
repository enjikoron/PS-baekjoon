#include<stdio.h>
#define INF 100000000
#define MAX 1000000
#define JIN 4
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
	int size;
}Que;
Que que;
void init() {
	que.size = 0;
}
void swap(Node *a, Node *b) {
	Node temp = *a;
	*a = *b;
	*b = temp;
}
void push(Node value) {
	que.data[que.size] = value;
	int k = que.size++;
	while (k > 0) {
		int i = (k - 1) / JIN;
		if (que.data[i].cost > que.data[k].cost) {
			swap(&que.data[i], &que.data[k]);
			k = i;
		}
		else { break; }
	}
}
void pop(Node* value) {
	*value = que.data[0];
	swap(&que.data[0], &que.data[--que.size]);
	int k = 0;
	while (1) {
		int i = k * JIN + 1;
		int min = k;
		for (int d = 0; d < JIN; d++) {
			if (i<que.size&&que.data[i].cost < que.data[min].cost) {
				min = i;
			}
			i++;
		}
		if (min == k) { break; }
		swap(&que.data[k], &que.data[min]);
		k = min;
	}
}
int isempty() {
	return que.size == 0;
}
int W[17][17];
int dp[131072][16];
int main() {
	int N;
	scanf_s("%d", &N);
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			scanf_s("%d", &W[i][j]);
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
		printf("%d %d bit", value.from, value.cost);
		for (int i = 0; i < N; i++) {
			if (isbit(value.visit, i))printf(" %d", i);
		}
		puts("");
		if (dp[value.visit][value.from] < value.cost) { continue; }
		dp[value.visit][value.from] = value.cost;
		if (value.visit == full) {
			if (value.from == 0) {
				result = value.cost;
				break;
			}
			else if (W[value.from][0] != 0) {
				temp.from = 0;
				temp.cost = value.cost + W[value.from][0];
				temp.visit = full;
				push(temp);
			}
			continue;
		}
		for (int i = 0; i < N; i++) {
			if (W[value.from][i] == 0) { continue; }
			if (isbit(value.visit, i)) { continue; }
			temp.from = i;
			temp.cost = value.cost + W[value.from][i];
			temp.visit = biton(value.visit, i);
			if (dp[temp.visit][temp.from] <= temp.cost) { continue; }
			dp[temp.visit][temp.from] = temp.cost;
			push(temp);
		}
	}
	printf("%d", result);
}
/*디버그
우선순위 큐로 누적 거리가 작은것부터 진행하는건 좋다. 하지만 마지막에서
처음으로 모든노드를 방문한 상태에서 바로 최초위치로가는 비용을 더하는게 아닌
비용을 더한걸 한번더 push를 해줘서 비교를 해줘야한다.*/