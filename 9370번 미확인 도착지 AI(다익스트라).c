#include<stdio.h>
#define INT 1000000000
int minn(int a, int b) {
	return a < b ? a : b;
}
int road[2001][2001];//교차점 사이 도로, 1부터 시작 0은 버리기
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
		int point[2001] = { 0 };
		for (int i = 0; i < t; i++) {
			int a;
			scanf_s("%d", &a);
			point[a] = 1;
		}//목적지에 가기 전 g나 h로 가서 그 사이에있는 도로를 건너야한다. 우선 거기까지 최단거리 구하기
		int visit[2001] = { 0 };//다익스트라
		visit[s] = 0;
		int distance[2001];
		for (int i = 0; i < 2001; i++) {
			distance[i] = INT;
		}
		for (int i = 0; i < 2001; i++) {
			distance[i] = road[s][i];//출발지에서 거리, 목적지는 g
		}
		distance[s] = 0;
		int min = INT;
		int near = -1;
		while (1) {//g와 h로의 거리 비교
			min = INT;
			near = -1;
			for (int i = 0; i < 2001; i++) {//출발점에서 가장가까운점찾기
				if (distance[i] < min && visit[i] == 0) {
					min = distance[i];
					near = i;
				}
			}
			if (near == -1) { break; }
			visit[near] = 1;
			for (int i = 0; i < 2001; i++) {
				distance[i] = minn(distance[i], distance[near] + road[near][i]);
			}
		}//새로운출발점: 도로건넌g, 도로건넌h
		int dish = distance[h];
		int disg = distance[g];
		int distancea[2001];
		for (int i = 0; i < 2001; i++) {//배열 초기화, g기준
			distancea[i] = INT;
			visit[i] = 0;
		}
		visit[g] = 1;
		visit[h] = 0;
		for (int i = 0; i < 2001; i++) {//이미 건넌기준으로
			distancea[i] = road[h][i] + road[h][g];
		}
		distancea[h] = road[h][g];
		distancea[g] = INT;
		while (1) {//목적지후보들중 비교
			min = INT;
			near = -1;
			for (int i = 0; i < 2001; i++) {//출발점에서 가장가까운점찾기
				if (distancea[i] < min && visit[i] == 0) {
					min = distancea[i];
					near = i;
				}
			}
			if (near == -1) { break; }
			visit[near] = 1;
			for (int i = 0; i < 2001; i++) {
				distancea[i] = minn(distancea[i], distancea[near] + road[near][i]);
			}
		}
		int distanceb[2001];
		for (int i = 0; i < 2001; i++) {//배열 초기화, h기준
			distanceb[i] = INT;
			visit[i] = 0;
		}
		visit[g] = 0;
		visit[h] = 1;
		//for (int i = 0; i < 2001; i++) {//이미 건넌기준으로
		//	distanceb[i] = road[g][i] + road[h][g];
		//}
		distanceb[g] = road[h][g];
		distanceb[h] = INT;
		while (1) {//목적지후보들중 비교
			min = INT;
			near = -1;
			for (int i = 0; i < 2001; i++) {//출발점에서 가장가까운점찾기
				if (distanceb[i] < min && visit[i] == 0) {
					min = distanceb[i];
					near = i;
				}
			}
			if (near == -1) { break; }
			visit[near] = 1;
			for (int i = 0; i < 2001; i++) {
				distanceb[i] = minn(distanceb[i], distanceb[near] + road[near][i]);
			}
		}
		for (int i = 1; i < 2001; i++) {
			if (point[i] == 1 && (distance[i] >= distance[g] + distancea[i] || distance[i] >= distance[h] + distanceb[i]) && distance[i] < INT) {
				printf("%d ", i);
			}
		}
		puts("");
	}
}
/*디버그
g-h를 건넌 뒤 건너기전 g, h의 거리를 0으로 해서 나중에 출력에서 비교작업할때 g h가 목적지 후보에 있으면 다리를건너기전 g h가 포함되서 다리를 안건너도 출력되어버림.
distanceb를 안적고 distance를적음
*/