#include<stdio.h>//legendary triangle algorithm
#include<math.h>
#pragma warning(disable:4996)

int getWarp(int dist) {
	int cnt = 0;
	int h = sqrt(dist);
	cnt += 2 * h - 1;
	int left = dist - h * h;
	if (left >= h) {
		cnt += left / h;
		left %= h;
	}
	if (left > 0) {
		cnt++;
	}
	return cnt;
}
int main() {
	int T;
	scanf("%d", &T);
	for (int zkdnsxj = 0; zkdnsxj < T; zkdnsxj++) {
		int x, y;
		scanf("%d %d", &x, &y);
		printf("%d\n", getWarp(y - x));
	}
}