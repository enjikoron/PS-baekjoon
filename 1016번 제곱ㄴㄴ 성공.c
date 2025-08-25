#include<stdio.h>
#include<math.h>
long int skip[2000000] = { 0 };
unsigned long long Startpoint(unsigned long long min, unsigned long long k) {
	if (min % k == 0) {
		return k;
	}
	else { return  min % k; }
}
int main() {
	unsigned long long min, max;
	scanf_s("%llu %llu", &min, &max);
	unsigned long long sqmax = sqrt(max);
	unsigned long long sqsqmax = sqrt(sqmax);
	unsigned long long startpoint;
	for (unsigned long long i = 2; i <= sqmax; i++) {
		unsigned long long k = i * i;
		startpoint = Startpoint(min, k);
		for (unsigned long long c = 1; (k*c)-startpoint <= max-min; c++) {
			skip[k* c-startpoint] = 1;
		}
	}
	unsigned long long count = 0;
	for (unsigned long long i = 0; i <= max - min; i++) {
		if (skip[i] == 0) {
			//for (unsigned long long c = 2; c <= sqmax; c++) {
			//	if ((i + min) % (c * c) == 0) {
				//	printf("%llu, %llu\t, %llu", i + min, c*c, (i+min)/(c*c));
				//	break;
				/*}*/
			//}
			count++;
		}
	}
	//printf("sqrt:%lf\n", sqrt(3253675681));
	//printf("sqmax:%llu\n", sqmax);
	printf("%llu\n", count);
}
