#include<stdio.h>
#define MAX 50000
int visit[1501][1501];//[최대][최소], 같은상태가 반복되면 실패 젠장 또 bfs야 난 bfs를 해야만해
typedef struct {
	int max;
	int min;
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
void push(Node value) {
	que.data[que.rear] = value;
	que.rear++; if (que.rear == MAX) que.rear = 0;
}
void pop(Node* value) {
	*value = que.data[que.front];
	que.front++; if (que.front == MAX)que.front = 0;
}
int isempty() {
	return que.front == que.rear;
}
int maxnum(int a, int b, int c) {
	int result = a;
	if (b > result)result = b;
	if (c > result)result = c;
	return result;
}
int minnum(int a, int b, int c) {
	int result = a;
	if (b < result)result = b;
	if (c < result)result = c;
	return result;
}
void refactor(int big, int small, int remain) {
	big -= small;
	small <<= 1;
	int b = maxnum(big, small, remain);
	int s = minnum(big, small, remain);
	if (visit[b][s] == 1) { return; }
	visit[b][s] = 1;
	push((Node) { b, s });
}
int main() {
	int rock[3];;
	scanf_s("%d %d %d", &rock[0], &rock[1], &rock[2]);
	int total = rock[0] + rock[1] + rock[2];
	if(((total)%3)){ puts("0"); return 0; }
	int aver = (total) / 3;
	Node value;
	int B, S;
	B = maxnum(rock[0], rock[1], rock[2]);
	S = minnum(rock[0], rock[1], rock[2]);
	visit[B][S] = 1;
	push((Node) { B, S });
	while (!isempty()) {
		pop(&value);
		if(value.max==aver&&value.min==aver) { puts("1"); return 0; }
		int max = value.max;
		int middle = total - value.max - value.min;
		int min = value.min;
		refactor(max, middle, min);
		refactor(max, min, middle);
		refactor(middle, min, max);
	}
	puts("0");
	return 0;
}