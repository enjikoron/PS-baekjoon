#include<stdio.h>//legendary triangle algorithm
#include<math.h>
long long int triangle(long long int i) {
	return (i + 1) * (i + 1) / 4;
}
int main() {
	long long int T;
	scanf_s("%lld", &T);
	for (int zkdnsxj = 0; zkdnsxj < T; zkdnsxj++) {
		long long int x, y;
		scanf_s("%lld %lld", &x, &y);
		long long int distance = y - x;
		long long int i = (2 * (long long int)sqrt(distance)) - 1;
		long long int h = (i / 2)+1;
		long long int count = 0;
		long long int remainder = distance - triangle(i);
		if (remainder >= h) {
			long long int mok = remainder / h;
			remainder -= mok * h;
			count += mok;
		}
		if (remainder > 0) {
			count++;
		}
		printf("%lld\n", count + i);
	}
}