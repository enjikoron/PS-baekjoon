#include<stdio.h>
#define HMAX 1200000
#define JIN 4
#define INF 100000000
typedef struct {
	int cost, time, arrive;
}Node;//구조체로 관리하면 swap같은거 할때 캐시를 적게쓰고 시간이 빠르다!
typedef struct {
	int arrive;
	int cost;
	int time;
	int next;//다음에 무엇을 참조할지 알려준다! -1이면 끝난것!
}Edge; //간선 리스트!
Edge edge[10000];//10000개만 선언해도 된다!
int head[101];//출발지점에서 첫번째 간선이 어디에있는지 알려준다!
int ecnt = 0;
typedef struct {
	Node node [HMAX];
	int size;
}Heap;
Heap heap;
void swap(int a, int b) {
	Node temp = heap.node[a];
	heap.node[a] = heap.node[b];
	heap.node[b] = temp;
}
void initheap() {
	heap.size = 0;
}
int push(Node value) {//4진탐색!
	if (heap.size == HMAX) { return -1; }
	heap.node[heap.size] = value;
	int i = heap.size++;
	while (i>0) {
		int s = (i-1) / JIN;
		if (heap.node[s].time > heap.node[i].time) {
			swap(s, i);
			i = s;
		}
		else { break; }
	}
	return 0;
}
int pop(Node* value) {
	if (heap.size == 0) { return -1; }
	*value = heap.node[0];
	heap.node[0] = heap.node[--heap.size];
	int i = 0;
	while (1) {
		int min = i;
		int s = i * JIN + 1;
		for (int k = 0; k < JIN; k++) {
			if (s<heap.size && heap.node[min].time>heap.node[s].time) { min = s; }
			s++;
		}
		if (min == i) { break; }
		swap(i, min);
		i = min;
	}
	return 0;
}
int isempty() {
	return heap.size == 0;
}
int map[101][10001];
int main() {
	int T;
	scanf_s("%d", &T);
	for (int test = 0; test < T; test++) {
		ecnt = 0;
		int N, M, K;
		scanf_s("%d %d %d", &N, &M, &K);
		for (int i = 0; i <= 100; i++) {
			head[i] = -1;
		}
		for (int i = 0; i < K; i++) {
			int start, arrive, cost, time;
			scanf_s("%d %d %d %d", &start, &arrive, &cost, &time);
			edge[ecnt] = (Edge){ arrive, cost, time, head[start] };
			head[start] = ecnt++;
		}
		for (int c = 0; c <= 100; c++) {
			for (int i = 0; i <= 10000; i++) {
				map[c][i] = INF;
			}
		}
		map[1][0] = 0;
		initheap();
		push((Node) { 0, 0, 1 });
		Node value;
		int nc, nt, next;
		int result = INF;
		while (!isempty()) {
			pop(&value);
			if (value.arrive == N) {
				result = value.time;
				break;
			}
			if (map[value.arrive][value.cost] < value.time) { continue; }
			next=head[value.arrive];
			while (next != -1) {//소요시간이 가장 작은것부터 우선순위 큐!
				nc = edge[next].cost + value.cost;
				if (nc > M) { next = edge[next].next; continue; }
				nt = value.time + edge[next].time;
				if (map[edge[next].arrive][nc]>nt) {
					map[edge[next].arrive][nc] = nt;
					push((Node) { nc, nt, edge[next].arrive });
				}
				next = edge[next].next;
			}
		}
		if (result == INF) {
			puts("Poor KCM");
		}
		else {
			printf("%d\n", result);
		}
	}
}