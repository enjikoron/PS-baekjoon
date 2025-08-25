#include<stdio.h>
#include<math.h>
typedef struct STUFF
{
	int value;
	int weight;
};
int calculator(struct STUFF stuff[100], int K, int Switch[100], int N) {
	int weight=0;
	int value = 0;
	for (size_t i = 0; i < N; i++) {
		if (Switch[i] == 0) {
			continue;
		}
		int dp = weight + stuff[i].weight;
		if (dp > K) {
			continue;
		}
		weight = dp;
		value += stuff[i].value;
	}
	return value;
}
int binary(int *a, int b) {
	int dp=1;
	for (size_t i = 0; i < b; i++) {
		dp *= 2;
	}
	if (*a - dp >= 0) {
		*a -= dp;
		return 1;
	}
	else { return 0; }
}

int main() {
	int N, K;
	struct STUFF stuff[100];
	scanf_s("%d %d", &N, &K);
	for (size_t i = 0; i < N; i++) {
		scanf_s("%d %d", &stuff[i].weight, &stuff[i].value);
	}
	int Switch[100] = { 0 };
	int version = (int)pow(2, N)-1;
	int versionhold = version;
	int maxvalue = 0;
	int *pversion = &version;
	while (1) {
		if (version == -1) {
			break;
		}
		versionhold = version;
		for (int i = N - 1; i >= 0; i--) {
			if (binary(pversion, i)) {
				Switch[i] = 1;
			}
			else { Switch[i] = 0; }
		}
		int A = calculator(stuff, K, Switch, N);
		if (A > maxvalue) {
			maxvalue = A;
		}
		version = versionhold - 1;
	}
	printf("%d", maxvalue);
}