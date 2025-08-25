#include<stdio.h>
#define MAX 5000
int onbit(int bit, int pos) {//pos는 위치, 0번부터 시작
	return bit | (1 << pos);
}
int visit(int bit, int pos) {
	return (bit & (1 << pos)) != 0 ? 1 : 0;//방문한적 있으면 1, 없으면 0
}
typedef struct {
	int data[MAX][2];
	int dist[MAX];
	int front;
	int rear;
}QUE;
QUE que;
void initque(QUE* que) {
	que->front = 0;
	que->rear = 0;
}
void peek(QUE* que, int* x, int* y, int* dist) {
	*x = que->data[que->front][0];
	*y = que->data[que->front][1];
	*dist = que->dist[que->front];
	que->front = (que->front + 1) % MAX;
}
void enque(QUE* que, int x, int y, int dist) {
	que->data[que->rear][0] = x;
	que->data[que->rear][1] = y;
	que->dist[que->rear] = dist;
	que->rear = (que->rear + 1) % MAX;
}
int isempty(QUE que) {
	return que.front == que.rear ? 1 : 0;//비면 1 차있으면 0
}
int dx[4] = { -1, 1, 0, 0 };
int dy[4] = { 0,0,-1,1 };
int main() {
	for(int test=0; test==0; ) {
		int dp[2048][10] = { 0 };//방문한곳 비트마스킹, 최근방문지, 도달하기까지 비용계산
		for (int i = 0; i < 2048; i++) {
			for (int c = 0; c < 10; c++) {
				dp[i][c] = 10000000;
			}
		}
		int map[20][20];
		int w, h;
		scanf_s("%d %d", &w, &h);
		if (w == 0 && h == 0) {
			break;
		}
		getchar();
		int d[11][2];//칸들의 좌표, 0은 시작점
		int dn = 1;//더러운칸 번호
		for (int i = 0; i < h; i++) {
			for (int c = 0; c < w; c++) {
				char k = getchar();
				if (k == '.') {
					map[i][c] = 0;//빈공간
				}
				else if (k == 'x') {
					map[i][c] = 1;//벽
				}
				else if (k == '*') {//더러운칸
					map[i][c] = 2;
					d[dn][0] = c;//x
					d[dn++][1] = i;//y
				}
				else if (k == 'o') {//시작점
					map[i][c] = 2;
					d[0][0] = c;
					d[0][1] = i;
				}
			}
			getchar();
		}
		/*for (int i = 0; i < h; i++) {
			for (int c = 0; c < w; c++) {
				printf("%d", map[i][c]);
			}
			puts("");
		}*/
		int cost[11][11] = { 0 };//각 칸에서 다른 칸으로 가는 비용(출발점 포함) d에 저장된 번호
		int op = 0;//0에서 다른칸들로 모두 이어지는지 검사, 안되면 -1출력
		for (int i = 0; i < dn; i++) {//각 칸에서 다른칸으로의 거리 구하기
			initque(&que);
			int skip[20][20] = { 0 };
			enque(&que, d[i][0], d[i][1], 0);
			skip[d[i][1]][d[i][0]] = 1;
			int a, b, c;
			while (!isempty(que)) {
				peek(&que, &a, &b, &c);
				for (int cc = 0; cc < 4; cc++) {
					int x = a + dx[cc];
					int y = b + dy[cc];
					if (x >= w || x < 0 || y >= h || y < 0) {
						continue;
					}
					else if (map[y][x] == 1||skip[y][x]==1) {
						continue;
					}
					else if (map[y][x] == 0) {
						enque(&que, x, y, c + 1);
						skip[y][x] = 1;
					}
					else if (map[y][x] == 2) {
						for (int q = 0; q < 11; q++){//해당번호 찾기
							if (d[q][0] == x && d[q][1] == y) {
								cost[i][q] = c + 1;
								if (i == 0) { op++; }
								printf("cost %d to %d is %d\n", i, q, c + 1);
								break;
							}
						}
						enque(&que, x, y, c + 1);
						skip[y][x] = 1;
					}
				}
			}
		}//이제 모든경우의수 구하기
		int list[30000][2];//0은 방문했던데 표기, 1은 마지막방문, dp를 불러오는데 기능
		int listcopy[30000][2];
		int lcout = 0;
		for (int i = 1; i < dn; i++) {//초기 list 생성
			int bit = onbit(1, i);//출발점과 다음 포인트 저장
			list[lcout][0] = bit;
			list[lcout++][1] = i;
			dp[bit][i] = cost[0][i];
		}
		for (int i = 0; i < dn-2; i++) {//반복횟수
			int ncout = 0;
			for (int c = 0; c < lcout; c++) {//전단계 리스트를 꺼내서 진행
				int bit = list[c][0];
				int last = list[c][1];
				for (int q = 1; q < dn; q++) {//방문안한 노드에 방문(0은출발점이므로제외)
					if (!visit(bit, q)) {
						int k = onbit(bit, q);
						int newcost = dp[bit][last] + cost[last][q];//전단계 dp에서 cost를 더한 값
						if (dp[k][q] > newcost) {//기존것보다 효율적이여야 리스트 추가
							listcopy[ncout][0] = k;
							listcopy[ncout++][1] = q;
							dp[k][q] = newcost;
							printf("dp k %d q %d cost %d\n", k, q, newcost);
						}
					}
				}
			}
			for (int c = 0; c < ncout; c++) {
				list[c][0] = listcopy[c][0];
				list[c][1] = listcopy[c][1];
			}
			lcout = ncout;
		}
		int result = 0;
		for (int i = 0; i < dn; i++) {
			result=onbit(result, i);
		}
		int min = 10000000;
		for (int i = 1; i < dn; i++) {//최종 도착지중 가장 비용 작은 데 실행
			if (min > dp[result][i]) {
				min = dp[result][i];
			}
		}
		if (min != 10000000&&op==dn-1) { printf("%d\n", min); }
		else { puts("-1"); }
	}
}
/*디버그 루프에서랑 거리에서 c 충돌
마지막 값 구하기위해 bit를 꽉 채울 때 onbit가 아닌 visit를 사용해서 결과가 안나옴*/