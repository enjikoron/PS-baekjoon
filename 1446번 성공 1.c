#include<stdio.h>
int min(int a, int b) {
	int res = a;
	if (res > b) {
		res = b;
	}
	/*if (res > c) {
		res = c;
	}*/
	return res;
}
int nodou(int a[], int cou, int v) {
	for (size_t i = 0; i < cou; i++) {
		if (a[i] == v) {
			return 0;
		}
	}
	return 1;
}
int loca(int a[], int v) {
	for (size_t i = 0; i < 26; i++) {
		if (a[i] == v) {
			return i;
		}
	}
	return -1;
}
int miniseq(int a[26], int visit[]) {
	int numb = 0;
	int minivalue = 1000000;
	for (int i = 0; i < 26; i++) {
		if (visit[i] == 1) {
			continue;
		}
		if (minivalue > a[i]) {
			numb = i;
			minivalue = a[i];
		}
	}
	return numb;
}
int main() {
	int N, D;
	int A = 0;
	int inf = 10000000;
	scanf_s("%d %d", &N, &D);
	int dit[26];
	for (int i = 0; i < 26; i++) {
		dit[i] = inf;
	}
	int a, b, c;
	int cou = 0;
	int p[26][26];
	for (int i = 0; i < 26; i++) {
		for (int j = 0; j < 26; j++) {
			p[i][j] = inf;
		}
	}
	int sequen[26];
	dit[cou] = 0;
	cou++;
	for (int i = 0; i < N; i++) {
		scanf_s("%d %d %d", &a, &b, &c);
		if (a > D || b > D) {
			continue;
		}
		if (nodou(dit, cou, a) == 1) {
			dit[cou] = a;
			cou++;
		}
		if (nodou(dit, cou, b) == 1) {
			dit[cou] = b;
			cou++;
		}
		if ((b - a) > c && p[loca(dit, a)][loca(dit, b)] > c) {
			p[loca(dit, a)][loca(dit, b)] = c;
		}
	}
	if (nodou(dit, cou, D) == 1) {
		dit[cou] = D;
		cou++;
	}
	for (int i = 0; i < cou; i++) {
		for (int j = 0; j < cou; j++) {
			if (p[i][j] == inf && dit[j] > dit[i]) {
				p[i][j] = dit[j] - dit[i];
			}
		}
	}
	for (size_t i = 0; i < 26; i++) {
		sequen[i] = dit[i];
	}
	int visit[26] = { 0 };
	for (size_t i = 0; i < cou; i++) {
		A = miniseq(dit, visit);
		for (int B = 0; B < cou; B++) {
			if (sequen[B] > sequen[A]) {
				dit[B] = min(dit[A] + p[A][B], dit[B]);
			}
		}
		visit[A] = 1;
	}
	printf("%d", dit[loca(sequen, D)]);
}