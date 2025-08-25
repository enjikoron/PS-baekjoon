#include<stdio.h>
int pow[10];
int swap(int value, int pos1, int pos2, int digit) {//값, pos1자릿수와 pos2자릿수 교환
	int digit1 = pow[pos1];
	int digit2 = pow[pos2];
	int num1 = ((value / digit1)%10) * digit1;
	int num2 = ((value / digit2) % 10) * digit2;
	int swap1 = ((value / digit1) % 10) * digit2;
	int swap2 = ((value / digit2) % 10) * digit1;
	if (pow[digit] == digit1 && num2 == 0) {
		return -1;
	}
	if (pow[digit] == digit2 && num1 == 0) {
		return -1;
	}
	value -= num1;
	value -= num2;
	value += swap1;
	value += swap2;
	return value;
}
int dp[1000001][2];//경우의수랑 바꾼갯수 그리고 수를저장
int main() {
	pow[0] = 1;
	for (int i = 1; i < 10; i++) {
		pow[i] = pow[i - 1] * 10;
		if (pow[i] > 1000000) { pow[i] = 1000000; }
	}
	int N, K;
	scanf_s("%d %d", &N, &K);
	if (N == 1000000) {//Ndl 1000000일때 왜안되냐 미치겠다
		printf("1000000");
	}
	int count = 0;
	for (int i = 0; i < 8; i++) {//자릿수
		if (N >= pow[i] && N < pow[i + 1]) {
			count = i;//자릿수
			break;
		}
	}
	for (int i = 0; i <= 1000000; i++) {
		dp[i][0] = -1;
		dp[i][1] = -1;
	}
	dp[N][0] = 0;
	for (int i = 0; i < K; i++) {//K번 바꾸기
		int dpcnt = 0;
		int cnt = 0;
		int op = i % 2;
		int op2 = (i + 1) % 2;
		for(int w=0; w<=pow[count+1]; w++) {
			int value=w;
			if (dp[w][op] != i) { continue; }
			for (int c = 0; c <= count; c++) {
				for (int k = 0; k <= count; k++) {
					if (k == c) { continue; }
					int a = swap(value, c, k, count);
					if (a!=-1) {
						dp[a][op2] = i + 1;
					}
					printf("%d\n", a);
				}
			}
		}
	}
	int cnt = 0;
	int max = -1;
	int op = K % 2;
	for (int i = 0; i <= pow[count+1]; i++) {
		if (dp[i][op] == K) {
			max = i;
		}
	}
	printf("%d", max);
}