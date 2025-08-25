#include<stdio.h>
int dp[65536][10][16] = { 0 };
int recall(int a[16][16], int skip, int price, int seller, int N, int step) {
	if (dp[skip][price][seller] != 0) { return dp[skip][price][seller]; }
	int bought[16] = { 0 };
	for (int i = 1; i <= N; i++) {
		bought[i] = binary(skip, i);
	}
	int mostvalue = -1;
	int op=0;
	int who=-1;
	for (int i = 2; i <= N; i++) {
		if (a[seller][i] >= price&&bought[i] == 0&&seller!=i) {
			int k = recall(a, skip + (1 << (i - 1)), a[seller][i], i, N, step+1);
			op = 1;
			if (mostvalue <= k) {
				mostvalue = k;
				who = i;
			}
		}
	}
	/*printf("\nstep %d\n", step);
	for (int i = 1; i <= N; i++) {
		printf(" %d", bought[i]);
	}
	printf("\nfrom %d who %d price more than %d\n", seller,who, price);*/
	if (op == 0) { dp[skip][price][seller] = 1;  return 1; }
	dp[skip][price][seller] = ++mostvalue;
	return mostvalue;
}
int binary(int a, int object) {//제일오른쪽이 1
		a >>= (object-1);
		return a & 1;
}
int main() {
	int N;
	scanf_s("%d", &N);
	int a[16][16];
	for (int c = 1; c <= N; c++) {
		for (int i = 1; i <= N; i++) {
			scanf_s("%1d", &a[c][i]);
		}
	}
	printf("%d", recall(a, 1, 0, 1, N, 1));
	//int skip[16] = { 0 };
	//int stuff[2] = { 1, 0 };//첫번째수는 파는사람, 두번째수는 거래되었떤가격
	//while (1) {
	//	int c = stuff[0];//주인
	//	int act = 0;
	//	int minivalue = 1000;
	//	for (int i = 1; i <= N; i++) {
	//		if (i == c) { continue; }
	//		if (a[c][i] >= skip[1] && skip[i] == 0&&a[c][i]<=minivalue) {
	//			minivalue = a[c][i];
	//			stuff[1] = a[c][i];
	//			stuff[0] = i;
	//			act++;
	//		}
	//	}
	//	skip[stuff[0]] = 1;
	//	if (act == 0) { break; }
	//}
	//int result=1;
	//for (int i = 2; i <= 15; i++) {
	//	if (skip[i] != 0) {
	//		result++;
	//	}
	//}
	//printf("%d", result);
}