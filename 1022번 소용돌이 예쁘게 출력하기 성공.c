#include<stdio.h>
#include<math.h>
int digit_count(int n) {
	if (n == 0) return 1;
	return (int)log10(abs(n)) + 1;
}
int absolute(int a) {
	return a > 0 ? a : -a;
}
int big(int a, int b) {
	return a > b ? a : b;
}
int small(int a, int b) {
	return a < b ? a : b;
}
void squarebase(int t, int a[5][50], int r1, int c1, int r2, int c2) {//t는 1보다 커야한다
	//printf("%d\n", t);
	int startvalue;//처음시작포인트
	int length = (t + 1) * 2;
	int edgelu;//왼쪽위꼭짓점
	int edgeld;//왼쪽아래꼭짓점
	int edgerd;//오른쪽아래꼭짓점
	int edgeru;//오른쪽위꼭짓점
	startvalue = (t * 2) * (t * 2) + 1;//최촛값은 전에 사각형의 넓이+1
	edgeld = startvalue + length - 2;
	edgerd = edgeld + length - 1;
	edgeru = edgerd + length - 1;
	if (-t >= c1 && -t <= c2) {
		for (int i = big(-t, r1); i <= small(r2, -t + length - 2); i++) {
			a[-t-c1][i-r1] = startvalue + i + t;
			//printf("%d %d: %d\n", -t - c1, i - r1, startvalue + i + t);
			//printf("%d\n", a[-t - c1][i - r1]);
		}
	}
	if (-t + length - 2 >= r1 && -t + length - 2 <= r2) {
		for (int i = big(-t, c1); i <= small(c2, -t + length - 1); i++) {
			a[i-c1][-t + length - 2-r1] = edgeld +i-(-t);
			//printf("%d %d: %d\n", i - c1, -t + length - 2 - r1, edgeld + i - (-t));
			//printf("%d\n", a[i - c1][-t + length - 2 - r1]);
		}
	}
	if (-t + length - 1 >= c1 && -t + length - 1 <= c2) {
		for (int i = small(-t + length - 2, r2); i >= big(r1, -t - 1); i--) {
			a[-t + length - 1-c1][i-r1] = edgerd +(-t+length-2)-i;
			//printf("%d %d: %d\n", -t + length - 1 - c1, i - r1, edgerd + (-t + length - 2) - i);
			//printf("%d\n", a[-t + length - 1 - c1][i - r1]);
		}
	}
	if (-t - 1 >= r1 && -t - 1 <= r2) {
		for (int i = small(-t + length - 1, c2); i >= big(c1, -t); i--) {
			a[i-c1][-t - 1-r1] = edgeru + (-t+length-1)-i;
			//printf("%d %d: %d\n", i - c1, -t - 1 - r1, edgeru + (-t + length - 1) - i);
			//printf("%d\n", a[i - c1][-t - 1 - r1]);
		}
	}
}
int main() {
	int r1, c1, r2, c2;
	scanf_s("%d %d %d %d", &r1, &c1, &r2, &c2);
	int a[5][50];//a[c][r];
	for (int i = 0; i < 5; i++) {
		for (int c = 0; c < 50; c++) {
			a[i][c] = 0;
		}
	}
	int start =big(absolute(r1), absolute(c1));
	int end =big(absolute(r2), absolute(c2));
	for (int i = 1; i <= big(start, end); i++) {
		squarebase(i, a, r1, c1, r2, c2);
	}
	if (0 >= c1 && 0 <= c2 && 0 >= r1 && 0 <= r2) { a[-c1][-r1] = 1; }
	if (1 >= c1 && 1 <= c2 && 0 >= r1 && 0 <= r2) { a[-c1 + 1][-r1] = 2; }
	if (1 >= c1 && 1 <= c2 && -1 >= r1 && -1 <= r2) { a[-c1 + 1][-r1 - 1] = 3; }
	if (0 >= c1 && 0 <= c2 && -1 >= r1 && -1 <= r2) { a[-c1][-r1 - 1] = 4; }
	int max = -1;
	for (int i = 0; i <= r2 - r1; i++) {
		for (int c = 0; c <= c2 - c1; c++) {
			if (a[c][i] > max) { max = a[c][i]; }
		}
	}
	//printf("max is %d\n", max);
	int count = 0;
	//printf("count is %d\n", count);
	count = digit_count(max);
	for (int i = 0; i <= r2 - r1; i++) {
		for (int c = 0; c <= c2 - c1; c++) {
			int k = digit_count(a[c][i]);
			for (int d = 0; d < count - k; d++) { printf(" "); }
			printf("%d ", a[c][i]);
		}
		puts("");
	}
}
/*디버그목록
	1. 배열의 열의 범위(세로줄), 행의범위(가로줄)이 잘못됨
	2. 그리고 매개변수와 인수로 들어가는 배열간에 크기차이가있었음([5]에[50]이들어감
	3. 또한 앞에게 c이고 뒤에께 r인데 크기설정을 반대로함
	4. 이차원 배열이 헷갈렸음
	*/