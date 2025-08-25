#include<stdio.h>
#define div 1000000003
int N, K, result;
int dp1[1000][1002][2];//첫번째 선택함
int dp2[1000][1002][2];//첫번째 선택안함
int main() {
	scanf_s("%d %d", &N, &K);
	dp1[0][1][1] = 1;
	dp2[0][0][0] = 1;
	if (K == 1)result++;
	for (int i = 1; i < N - 1; i++) {
		for (int j = 0; j <= i + 1 ; j++) {
			if (dp1[i - 1][j][0]) {
				if (dp1[i - 1][j][0] >= div)dp1[i - 1][j][0] -= div;
				dp1[i][j][0] += dp1[i - 1][j][0];
				dp1[i][j + 1][1] += dp1[i - 1][j][0];
				if (j + 1 == K) { result += dp1[i - 1][j][0]; if (result >= div)result -= div; }
			}
			if ((dp1[i - 1][j][1])) {
				if (dp1[i - 1][j][1] >= div)dp1[i - 1][j][1] -= div;
				dp1[i][j][0] += dp1[i - 1][j][1];
			}
		}
	}
	for (int i = 1; i < N ; i++) {
		for (int j = 0; j <= i + 1 ; j++) {
			if (dp2[i - 1][j][0]) {
				if (dp2[i - 1][j][0] >= div)dp2[i - 1][j][0] -= div;
				dp2[i][j][0] += dp2[i - 1][j][0];
				dp2[i][j + 1][1] += dp2[i - 1][j][0];
				if (j + 1 == K) { result += dp2[i - 1][j][0]; if (result >= div)result -= div; }
			}
			if ((dp2[i - 1][j][1])) {
				if (dp2[i - 1][j][1] >= div)dp2[i - 1][j][1] -= div;
				dp2[i][j][0] += dp2[i - 1][j][1];
			}
		}
	}
	printf("%d", result);
}
/*i-2에서 바로 i를 구하는 식으로 갔더니 알고봤더니 i-1을 고려하지 않아 누락도니 경우의수가 있었다.
i-2가 선택되지않은 경우에서 i를 바로볼경우 i-1을 선택하고 i를 선택하지않은경우, i-1을 선택하지않고 i를
선택한경우가 있는데 이렇게되면 이전의 경우에서 이미 i-1이 전에 고려되었으나 그 경우가 i에 전이되지 않은
것이므로 경우가 누락된다. 그래서 그 경우까지 합쳐서 2를 더하려해도
i-2에 선택된경우와 안선택된 경우가 혼재되어있어 부정확해진다.
따라서 이전을 선택했었는지 경우까지 dp에 집어넣은다음 하나하나 계산해야한다.. */