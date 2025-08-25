#include<stdio.h>
typedef struct {
	int start;
	int end;
	int cost;
} Shortcut;
int findstart(Shortcut shortcut[12], int i, int c) {
	for (c; c < 12; c++) {
		if (shortcut[c].start == i) {
			return c;
		}
	}
	return 12;
}
int main() {
	int N, D;
	scanf_s("%d %d", &N, &D);
	int a, b, c;
	int cou = 0;
	int dp[10001];
	for (int i = 0; i <= D; i++) {
		dp[i] = i;
	}
	Shortcut shortcut[13];
	for (int i = 0; i <= 12; i++) {
			shortcut[i].start= -1;
			shortcut[i].end = -1;
			shortcut[i].cost = -1;
		}
	int count = 0;
	for (int i = 0; i < N; i++) {
		scanf_s("%d %d %d", &a, &b, &c);
		if (b > D || (b - a) <= c) {
			continue;
		}
		int df = 0;
		int check = 0;
		for (int k = 0; k < N; k++) {
			df = findstart(shortcut, a, df);
			if (df == 12) { break; }
			if (shortcut[df].end==b) {
				check = 1;
				if (shortcut[df].cost > c) { shortcut[df].cost = c; }
			}
			df++;
		}
		if (check == 0) {
			shortcut[count].start = a;
			shortcut[count].end = b;
			shortcut[count].cost = c;
		}
		count++;
	}
	for (int i = 0; i < D; i++) {
		if (dp[i + 1] > dp[i] + 1) {
			dp[i + 1] = dp[i] + 1;
		}
		int c = 0;
		for (int k = 0; k < N; k++) {
			//if(shortcut[k].start==i){if(dp[shortcut[k].end]>dp[i]+shortcut[k].cost){dp[shortcut[k].end]=dp[i]+shortcut[k].cost;}}
			c = findstart(shortcut, i, c);
			if (shortcut[c].start != -1) {
				int dest = shortcut[c].end;
				int cost = shortcut[c].cost;
				if (dp[dest] > dp[i] + cost) {
					dp[dest] = dp[i] + cost;
				}
			}
			c++;
		}
	}
	printf("%d\n", dp[D]);
	return 0;
}