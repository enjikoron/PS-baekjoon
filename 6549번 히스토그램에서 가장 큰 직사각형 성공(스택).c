#include<stdio.h>
#define MAX 100000
long long int d[100000] = { 0 };
long long int stack[MAX][3];
int top = 0;
int main() {
	while (1) {
		int n;
		scanf_s("%d", &n);
		if (n == 0) { return; }
		for (int i = 0; i < n; i++) {
			scanf_s("%lld", &d[i]);
		}
		long long int max = -1;
		long long int k = -1;
		stack[top][0] = 0;
		stack[top][1] = d[0];
		stack[top++][2] = 0;
		for (long long int i = 1; i < n; i++) {//i랑 h[i]
			int a = -1;
			while (top>0&&stack[top - 1][1] > d[i]) {
				top--;
				k = (i - stack[top][2]) * stack[top][1];
				a = stack[top][2];
				if (max < k) { max = k; }
			}
			stack[top][0] = i;
			stack[top][1] = d[i];
			if (a == -1) {
				stack[top++][2] = i;
			}
			else {
				stack[top++][2] = a;
			}
		}
		for (int i = top - 1; i >= 0; i--) {
			top--;
			k = (n - stack[top][2]) * stack[top][1];
			if (max < k) { max = k; }
		}
		printf("%lld\n", max);
	}
}
/*디버그
스택구조를 처음쓰다보니 스택에 실수가 있던것같음 다시작성하니 해결
스택으로 처리하다보니 이미 pop된 부분을 간과하는 실수가 있었음
왼쪽 시작부분도 기록하니 해결*/