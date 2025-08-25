#include<stdio.h>
int main() {
	int T;
	scanf_s("%d", &T);
	getchar();

	int k = 0;
	for (int zkdnsxj = 0; zkdnsxj < T; zkdnsxj++) {
		char a[203];
		a[200] = -1;
		a[201] = -1;
		a[202] = -2;
		int k;
		for(k=0; k<200; k++){
			a[k] = getchar();
			if (a[k] == '\n') {
				a[k] = '\0';
				break;
			}
		}//1은 49, 0은 48
		int mod = 0;
		int result = 1;//결과, 1이 성공
		for (int i = 0; i < k; ) {
			int operated = 0;
			if (a[i] == '0') {
				if (a[i + 1] != '1') {
					result = -1;
					break;
				}
				else { i+=2; }
			}
			else if (a[i] == '1') {
				if (a[i] == '1' && a[i + 1] == '0' && a[i + 2] == '0') {
					operated = 1;
					i += 3;
					while (a[i] == '0') {
						i++;
					}
				}
				int count=0;
				if (a[i] == '1'&&operated==1) {
					operated = 2;
					while (a[i] == '1') {
						i++;
						count++;
					}
				}
				if (operated != 2) {
					result = -1;
					break;
				}
				if (a[i-1] == '1' && a[i] == '0' && a[i + 1] == '0') {
					i--;
					if (count == 1) {
						result = -1;
						break;
					}
				}
			}
		}
		if (result == -1) {
			printf("NO\n");
		}
		else if (result == 1) {
			printf("YES\n");
		}
	}
}