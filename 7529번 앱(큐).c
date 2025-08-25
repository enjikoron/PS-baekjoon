#include<stdio.h>
#define MAX 100000
#define INT 2147483647
typedef struct {
	int sumcost[MAX];
	int summemory[MAX];
	int skipcopy[MAX][100];
	int front;
	int rear;
}QUE;
QUE que;
void initque(QUE* que) {
	que->front = 0;
	que->rear = 0;
}
void peek(QUE* que, int* sumcost, int* summemory, int skip[100], int N) {
	*sumcost = que->sumcost[que->front];
	*summemory = que->summemory[que->front];
	for (int i = 0; i < N; i++){
		skip[i] = que->skipcopy[que->front][i];
	}
	que->front = (que->front + 1) % MAX;
}
void enque(QUE* que, int sumcost, int summemory, int skip[100], int N) {
	que->sumcost[que->rear] = sumcost;
	que->summemory[que->rear] = summemory;
	for (int i = 0; i < N; i++) {
		que->skipcopy[que->rear][i] = skip[i];
	}
	que->rear = (que->rear + 1) % MAX;
}
int isempty(QUE *que) {
	return que->front == que->rear ? 1 : 0;//비면 1 아니면 0
}
int main() {
	int N, M;
	scanf_s("%d %d", &N, &M);
	int app[100];
	for (int i = 0; i < N; i++) {
		scanf_s("%d", &app[i]);
	}
	int cost[100];
	for (int i = 0; i < N; i++) {
		scanf_s("%d", &cost[i]);
	}
	int dp[10001] = { 0 };//배낭문제 변형, 배낭용량(M)이 다 차지 않게 하고 배낭 안 cost가 가장 높게 해야함
	//원래는 들어간 물건 갯수, 남은 메모리 용량을 배열변수로 넣고 거기에 그 상태에서 최솟값을 구했음
	//허나 여기선 그게 안되므로 들어간 물건 갯수, 비용으로 한다.(동일비용 최대한 많은 메모리가 들어가는 식)
	//생각해보니 갯수는 상관없을것같아서 빼기
	for (int i = 0; i < 10000; i++) {
		dp[i] = -1;
	}
	int skip[100] = { 0 };
	int sumcost;
	int summemory;
	int min = INT;
	initque(&que);
	for (int i = 0; i < N; i++) {
		skip[i] = 1;
		if (app[i] >= M) {
			if (cost[i] < min) {
				min = cost[i];
			}
			continue;
		}
		enque(&que, cost[i], app[i], skip, N);
		skip[i] = 0;
	}
	while (!isempty(&que)) {
		peek(&que, &sumcost, &summemory, skip, N);//큐에서 정보 꺼내기
		for (int i = 0; i < N; i++) {
			if (skip[i] == 1) {
				continue;
			}
			int mem = summemory + app[i];
			int cos = sumcost + cost[i];
			if (mem >= M) {
				if (cos < min) {
					min = cos;
				}
				continue;
			}
			if (dp[cos] < mem) {//동일비용 더 많은 메모리
				dp[cos] = mem;
				skip[i] = 1;
				enque(&que, cos, mem, skip, N);
				skip[i] = 0;
			}
		}
	}
	printf("%d", min);
}