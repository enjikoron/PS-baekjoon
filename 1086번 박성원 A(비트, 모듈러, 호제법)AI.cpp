#include<stdio.h>
#include<string.h>
#define MAX 100000
int N, K;
long long int trial;
long long int solved;
char nstring[17][100];
long long int dp[100000][100];
int digit[100000];
int head[100000];
int powk[10000];
int isbit(int x, int pos) {
	return (x & (1 << pos)) != 0;
}
int biton(int x, int pos) {
	return (x | (1 << pos));
}
int remainder(int value, int digit) {
	return (value * powk[digit-1]) % K;
}
long long int gcd(long long int a, long long int b) {
	if (b == 0) {
		return a;
	}
	return gcd(b, a % b);
}
int main() {
	scanf_s("%d", &N); getchar();
	for (int i = 0; i < N; i++) {
		fgets(nstring[i], sizeof(nstring[i]), stdin);
		nstring[i][strcspn(nstring[i], "\n")] = '\0';
	}
	scanf_s("%d", &K);
	/*printf("K %d\n", K);*/
	powk[0] = 1;
	for (int i = 1; i < 10000; i++) {
		powk[i] = (powk[i - 1] * 10) % K;
	}
	for (int i = 0; i < N; i++) {
		int nbit = biton(0, i);
		int remain = 0;
		int count = 1;
		digit[nbit] = strlen(nstring[i]);
		for (int k = digit[nbit]-1; k >= 0; k--) {
			remain += remainder(nstring[i][k] - '0', count++);
		}
		remain = remainder(remain, 1);
		head[nbit] = remain;
		dp[nbit][remain] = 1;
		/*printf("%d\n", head[nbit]);*/
	}
	for (int bit = 1; bit < (1 << N); bit++) {
		for (int remain = 0; remain < K; remain++) {
			if (dp[bit][remain]==0)continue;
			for (int i = 0; i < N; i++) {
				if (isbit(bit, i))continue;
				int nbit = biton(bit, i);
				int abit = biton(0, i);
				digit[nbit] = digit[bit] + digit[abit];
				int right = remain;
				int left = remainder(head[abit], digit[bit]+1);
				dp[nbit][(right + left)%K] += dp[bit][remain];
			}
		}
	}
	for (int remain = 0; remain < K; remain++) {
		trial += dp[(1 << N) - 1][remain];
	}
	solved = dp[(1 << N) - 1][0];
	long long int g;
	if (solved == 0) { trial = 1; }
	else {
		while ((g = gcd(solved, trial)) != 1) {
			solved = solved / g;
			trial = trial / g;
		}
	}
	printf("%lld/%lld", solved, trial);
}
/*알고리즘: 모듈러 계산, 유클리드 호제법
모듈러게산: a*b의 mod K를 구할때 ((a mod K)*(b mod K)) mod K로 하면 큰수도 계산할수있다. 
여기선 b가 10의 지수였고 (((b/10)mod k)*10 )mod K를 이용해 미리 mod를 구해놓음으로써 큰수도 계산 할 수 있다.
(a+b)%K는 (a%K+b%K)%K랑 같다.
유클리드 호제법: 두 수의 최대공약수를 구할 때 a와 b의 최대공약수는 b와 a%b의 최대공약수와 같다.
long long int를 다룰때 long long int와 연관된것들은 똑같이 long long int를 쓰는게 낫다
*/