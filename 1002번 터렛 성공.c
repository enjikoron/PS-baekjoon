#include<stdio.h>
#include<math.h>
int main() {
	int T;
	double xa, ya, xb, yb, ra, rb;
	scanf_s("%d", &T);
	for (int i = 0; i < T; i++) {
		scanf_s("%lf %lf %lf", &xa, &ya ,&ra);
		scanf_s("%lf %lf %lf", &xb, &yb, &rb);
		double distance = sqrt((xa - xb) * (xa - xb) + (ya - yb) * (ya - yb));
		if (xa == xb && ya == yb && ra == rb) { printf("-1"); }
		else if (distance >ra+rb) {
			printf("0\n");
		}
		else if (distance == ra + rb) {
			printf("1\n");
		}
		else if (distance + ra == rb) {
			printf("1\n");
		}
		else if (distance + rb == ra) {
			printf("1\n");
		}
		else if (xa + ra > xb + rb && xa - ra<xb - rb && ya + ra>yb + rb && ya - ra < yb - rb) {
			printf("0\n");
		}
		else if (xb + rb > xa + ra && xb - rb<xa - ra && yb + rb>ya + ra && yb - rb < ya - ra) {
			printf("0\n");
		}
		else if (distance < ra + rb) {
			printf("2\n");
		}

	}
}