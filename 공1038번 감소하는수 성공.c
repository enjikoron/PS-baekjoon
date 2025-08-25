#include<stdio.h>
int printnum(long long int a[10], int s) {
	for (int i = s - 1; i >= 0; i--) {
		printf("%lld", a[i]);
	}
	puts("");
}
int numup(long long int a[10], int s) {
	a[0]++;
	for (int i = 0; i < s; i++) {
		if (i == s - 1) {
			if (a[i] == 10) {
				a[i] = i;
				return 1;
			}
			break;
		}
		else if (a[i] >= 10 || a[i] >= a[i + 1]) {
			a[i] = i;
			a[i + 1]++;
		}
		else {
			break;
		}
	}
	return 0;
}
int main() {
	int N;
	scanf_s("%d", &N);
	if (N >= 1023) { printf("-1"); return 0;}
	long long int a[10];
	for (int i = 0; i < 10; i++) {
		a[i] = i;
	}
	int s = 1;
	int over = 0;
	int k = 0;
	for (int i = 0; i < N; i++) {
		if (s == 11) { s = 10; over = 1; break; }
		//printf("%d\n", k++);
		if (numup(a, s) == 1) { s++; }
		//printnum(a, s);
	}
	long long int result = 0;

	for (int i = 0; i < s; i++) {
		for (int c = 0; c < i; c++) {
			a[i] *= 10;
		}
		result += a[i];
	}
	printf("%lld", result);
}
//디버그: 자료형 9876543210을 출력하기에 int는 너무 작았다
//main함수에서 return 0이 아닌 다른 수를 return하면 런타임오류가 뜰 수 있다.