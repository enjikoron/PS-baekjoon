#include<stdio.h>
#include<math.h>
long int dp[2000000] = { 0 };
long int skip[2000000] = { 0 };
int test(long int dp[2000000], double sqmax, long int i, int* y, long long unsigned int min) {
	if (skip[i - min] == -1) {
		return 0;
	}
	for (long int a = 2; a <= sqmax; a++) {
		if (dp[a] == -1) {
			continue;
		}
		if (i % dp[a] == 0) {
			*y = a * a;
			return 0;
			break;
		}
	}
	return 1;
}
int main() {
	long long unsigned int min, max;
	scanf_s("%llu %llu", &min, &max);
	double sqmax = sqrt(max);
	double sqsqmax = sqrt(sqmax);
	int n = 1;
	for (size_t i = 2; i <= sqmax; i++) {
		if (dp[i] == 0) {
			dp[i] = i * i;
			/*if (i <= sqsqmax) {*/
			while ((i * i * n) <= sqmax) {
				dp[i * i * n] = -1;
				n++;
				//}
			}
		}

		//else {
		//	//if (i <= sqsqmax) {
		//		while ((i * i * n) <= sqmax) {
		//			dp[i * i * n] = -1;
		//			n++;
		//		//}
		//	}
		//}
		n = 1;
	}
	int count = 0;
	long int y = 0;
	int* yp = &y;
	long int mm = max - min;
	for (long int i = min; i <= max; i++) {
		if (test(dp, sqmax, i, yp, min)) {
			count++;
		}
		else if (y != 0) {
			for (long int j = 0; y * j <= mm; j++) {
				skip[(i - min) + y * j] = -1;
			}
		}
		y = 0;
	}
	printf("%d", count);
}