#include<stdio.h>
#define MAX 100000
#define INF 10000000
#define JIN 4
typedef struct {
	int first;
	int pos;//다음위치
	int pre;//이전의 색
	int cos;//지금까지의 비용합
}Node;
typedef struct {
	Node data[MAX];
	int size;
}Heap;
Heap heap;
void swap(Node *a, Node *b) {
	Node temp = *a;
	*a = *b;
	*b = temp;
}
void initheap() {
	heap.size = 0;
}
void push(Node value) {
	heap.data[heap.size] = value;
	int k = heap.size++;
	while (k > 0) {
		int i = (k - 1) / JIN;
		if (heap.data[i].cos > heap.data[k].cos) {
			swap(&heap.data[i], &heap.data[k]);
			k = i;
		}
		else { break; }
	}
}
void pop(Node* value) {
	*value = heap.data[0];
	swap(&heap.data[0], &heap.data[--heap.size]);
	int k = 0;
	while (1) {
		int minv = heap.data[k].cos;
		int min = k;
		int i = k * JIN + 1;
		for (int j = 0; j < JIN; j++) {
			if (i < heap.size && minv > heap.data[i].cos) {
				minv = heap.data[i].cos;
				min = i;
			}
			i++;
		}
		if (min == k) { break; }
		swap(&heap.data[k], &heap.data[min]);
		k = min;
	}
}
int isempty() {
	return heap.size == 0;
}
int dp[3][3][1000];//최초색, 현재색, 위치, 비용
int main() {
	for (int i = 0; i < 1000; i++) {
		for (int j = 0; j < 3; j++) {
			for (int c = 0; c < 3; c++) {
				dp[j][c][i] = INF;
			}
		}
	}
	int N;
	int home[1000][3];
	scanf_s("%d", &N);
	for (int i = 0; i < N; i++) {
		scanf_s("%d %d %d", &home[i][0], &home[i][1], &home[i][2]);//빨 초 파
	}
	push((Node) { 0, 1, 0, home[0][0] });//최초위치는 미리넣고시작
	push((Node) { 1, 1, 1, home[0][1] });
	push((Node) { 2, 1, 2, home[0][2] });
	Node value;
	int result;
	while (!isempty()) {
		pop(&value);
		if (value.pos == N-1) {
			for (int i = 0; i < 3; i++) {
				if (i == value.pre) { continue; }
				if (i == value.first) { continue; }
				if (dp[value.first][i][value.pos] > value.cos + home[value.pos][i]) {
					dp[value.first][i][value.pos] = value.cos + home[value.pos][i];
				}
				else { continue; }
				push((Node) { value.first, value.pos + 1, i, value.cos + home[value.pos][i] });
			}
			continue;
		}
		if (value.pos == N) {
			result = value.cos;
			break;
		}
		for (int i = 0; i < 3; i++) {
			if (i == value.pre) { continue; }
			if (dp[value.first][i][value.pos] > value.cos + home[value.pos][i]) {
				dp[value.first][i][value.pos] = value.cos + home[value.pos][i];
			}
			else { continue; }
			push((Node) { value.first, value.pos + 1, i, value.cos + home[value.pos][i] });
		}
	}
	printf("%d", result);
}