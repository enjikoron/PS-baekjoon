#include<stdio.h>
typedef struct STUFF
{
	int weight;
	int value;
};
int dp[100001];
int compare(int a, int b) {
	return a > b ? a : b;
}
/*int max(int weight, int stage, struct STUFF stuff[100], int dp[100][100001], int N) {
	if (stage == N) { return 0; }
	if (dp[stage][weight] != -1) { return dp[stage][weight]; }
	if (stuff[stage].weight > weight) {//만약 해당 단계의 물건이 남은 무게보다 크면 다음단계로 넘어간다.
		dp[stage][weight] = max(weight, stage + 1, stuff, dp, N);
		return dp[stage][weight];
	}
	int a = max(weight - stuff[stage].weight, stage + 1, stuff, dp, N) + stuff[stage].value;
	int b = max(weight, stage + 1, stuff, dp, N);
	dp[stage][weight] = compare(a, b);
	return dp[stage][weight];
}*/
int main() {
	int N, K;
	scanf_s("%d %d", &N, &K);
	struct STUFF stuff[100];
	for (int i = 0; i < N; i++) {
		scanf_s("%d %d", &stuff[i].weight, &stuff[i].value);
	}

	for (int j = 0; j < 100001; j++) {
		dp[j] = 0;//이는 무게가 j일때 가치의 최댓값
	}
	for (int i = 0; i < N; i++) {//각단계별로 무게가 c일때 가질 수 있는 가치 업데이트함. 기존값(안담을때)vs담을때(이것은 담았을때 무게가 c가 되게 이전단계에서 구한 c-물건무게의 dp에서 물건가치를 더함
		for (int c = K; c >= 0; c--) {
			if (stuff[i].weight > c) {
				continue;
			}

			dp[c] = compare(dp[c], dp[c - stuff[i].weight] + stuff[i].value);
		}
	}
	printf("%d", dp[K]);
	//printf("%d", max(K, 0, stuff, dp, N));
	return 0;
}