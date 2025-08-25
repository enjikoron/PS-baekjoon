#include<stdio.h>
int inf = 100000000;
void minivalue(int a[50], int N, int P[]) {
	int mini = inf;
	int k = 0;
	for (size_t c = 0; c < N; c++) {
		mini = inf;
		for (size_t i = 0; i < N; i++) {
			if (a[i] < mini) {
				mini = a[i];
				k = i;
			}
		}
		a[k] = inf;
		P[k] = c;
	}
}
int main() {
	int P[50] = { 0 };
	int A[50] = { 0 };
	int B[50] = { 0 };
	int N;
	int RA[50];
	for (size_t i = 0; i < 50; i++) {
		P[i] = -1;
	}
	scanf_s("%d", &N);
	int v;
	for (size_t i = 0; i < N; i++) {
		scanf_s("%d", &v);
		A[i] = v;
		RA[i] = v;
	}
	minivalue(RA, N, P);
	for (size_t i = 0; i < N; i++) {
		B[P[i]] = A[i];
	}
	for (size_t i = 0; i < N; i++) {
		printf("%d ", P[i]);
	}
}