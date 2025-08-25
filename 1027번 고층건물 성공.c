#include<stdio.h>
long long int abs(long long int n) {
	if (n >= 0) { return n; }
	else { return -n; }
}
int main() {
	int N;
	scanf_s("%d", &N);
	long long int building[50] = { 0 };
	for (int i = 0; i < N; i++) {
		scanf_s("%lld", &building[i]);
	}
	long double maxtan = -1000000000;
	long double mintan = 1000000000;
	long double tan;
	int mostoutlook = -1;//0은 번호 1은 갯수
	for (long long int c = 0; c < N; c++) {
		int outlook = 0;
		maxtan = -1000000000;
		mintan = 1000000000;
		for (long long int i = 0; i < N; i++) {
			if (c == i) {
				continue;
			}
			if (c < i) {
				tan = (long double)(building[i]-building[c]) / (long double)(i - c);
				if (tan > maxtan) {
					outlook++;
					maxtan = tan;
				}
			}
			if (c > i) {
				long long int b = c-i-1;
				tan = (long double)(building[c]-building[b]) / (long double)(c-b);
				if (tan < mintan) {
					outlook++;
					mintan = tan;
				}
			}
		}
		if (outlook > mostoutlook) {
			mostoutlook = outlook;
		}
	}

	printf("%d", mostoutlook);
}