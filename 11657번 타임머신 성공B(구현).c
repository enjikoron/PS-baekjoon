#include<stdio.h>
#define MAX 5000
typedef struct {
	int data[MAX][2];
	int rear;
	int front;
}QUE;
QUE que;
void initque(QUE* que) {
	que->rear = 0;
	que->front = 0;
}
void enque(QUE* que, int x, int y) {
	que->data[que->rear][0] = x;
	que->data[que->rear][1] = y;
	que->rear = (que->rear + 1) % MAX;
}
void peek(QUE* que, int* x, int* y) {
	*x = que->data[que->front][0];
	*y = que->data[que->front][1];
	que->front = (que->front + 1) % MAX;
}
int isempty(QUE* que) {
	return que->rear == que->front ? 1 : 0;
}
int main() {
	int europe[25][25];
	int R, C;
	scanf_s("%d %d", &R, &C);
	getchar();
	int mx, my;
	int zx, zy;
	for (int i = 0; i < R; i++) {
		for (int c = 0; c < C; c++) {
			char k=getchar();
			if (k == '.')europe[i][c] = 0;
			else if (k == '|')europe[i][c] = 1;
			else if (k == '-')europe[i][c] = 2;
			else if (k == '+')europe[i][c] = 3;
			else if (k == '1')europe[i][c] = 4;
			else if (k == '2')europe[i][c] = 5;
			else if (k == '3')europe[i][c] = 6;
			else if (k == '4')europe[i][c] = 7;
			else if (k == 'M') { europe[i][c] = 8; mx = c; my = i; }
			else if (k == 'Z') { europe[i][c] = 9; zx = c; zy = i; }
		}
		getchar();
	}
	int visit[25][25] = { 0 };
	int plusx[4] = { 0,0,-1,1 };
	int plusy[4] = { 1,-1,0,0 };
	int verticx[2] = { 0,0 };
	int verticy[2] = { 1,-1 };
	int horizonx[2] = { 1,-1 };
	int horizony[2] = { 0,0 };
	int ax[2] = { 1,0 };
	int ay[2] = { 0,1 };
	int bx[2] = { 0,1 };
	int by[2] = { -1,0 };
	int cx[2] = { -1,0 };
	int cy[2] = { 0,-1 };
	int dx[2] = { -1,0 };
	int dy[2] = { 0,1 };
	int start_x=-1;
	int start_y=-1;
	for (int i = 0; i < 4; i++) {
		int a = mx + plusx[i];
		int b = my + plusy[i];
		if (a < 0 || a >= C || b < 0 || b >= R) { continue; }
		if (i == 0) {//아래
			if (europe[b][a] == 1 || europe[b][a] == 3 || europe[b][a] == 5 || europe[b][a] == 6) {
				start_x = a;
				start_y = b;
			}
		}
		else if (i == 1) {//위
			if (europe[b][a] == 1 || europe[b][a] == 3 || europe[b][a] == 4 || europe[b][a] == 7) {
				start_x = a;
				start_y = b;
			}
		}
		else if (i == 2) {//왼쪽
			if (europe[b][a] == 2 || europe[b][a] == 3 || europe[b][a] == 4 || europe[b][a] == 5) {
				start_x = a;
				start_y = b;
			}
		}
		else if (i == 3) {//오른쪽
			if (europe[b][a] == 2 || europe[b][a] == 3 || europe[b][a] == 6 || europe[b][a] == 7) {
				start_x = a;
				start_y = b;
			}
		}
	}
	if (start_x == -1) {
		for (int i = 0; i < 4; i++) {
			int a = zx + plusx[i];
			int b = zy + plusy[i];
			if (a < 0 || a >= C || b < 0 || b >= R) { continue; }
			if (i == 0) {//아래
				if (europe[b][a] == 1 || europe[b][a] == 3 || europe[b][a] == 5 || europe[b][a] == 6) {
					start_x = a;
					start_y = b;
				}
			}
			else if (i == 1) {//위
				if (europe[b][a] == 1 || europe[b][a] == 3 || europe[b][a] == 4 || europe[b][a] == 7) {
					start_x = a;
					start_y = b;
				}
			}
			else if (i == 2) {//왼쪽
				if (europe[b][a] == 2 || europe[b][a] == 3 || europe[b][a] == 4 || europe[b][a] == 5) {
					start_x = a;
					start_y = b;
				}
			}
			else if (i == 3) {//오른쪽
				if (europe[b][a] == 2 || europe[b][a] == 3 || europe[b][a] == 6 || europe[b][a] == 7) {
					start_x = a;
					start_y = b;
				}
			}
		}
	}
	initque(&que);
	enque(&que, start_x, start_y);
	int X, Y, figure;
	int spot_x;
	int spot_y;
	while (!isempty(&que)) {
		peek(&que, &X, &Y);
		figure = europe[Y][X];
		if (figure == 1) {
			for (int i = 0; i < 2; i++) {
				int x = X + verticx[i];
				int y = Y + verticy[i];
				if (visit[y][x] == 1) { continue; }
				visit[y][x] = 1;
				enque(&que, x, y);
			}
		}
		else if (figure == 2) {
			for (int i = 0; i < 2; i++) {
				int x = X + horizonx[i];
				int y = Y + horizony[i];
				if (visit[y][x] == 1) { continue; }
				visit[y][x] = 1;
				enque(&que, x, y);
			}
		}
		else if (figure == 3) {
			for (int i = 0; i < 4; i++) {
				int x = X + plusx[i];
				int y = Y + plusy[i];
				if (visit[y][x] == 1) { continue; }
				visit[y][x] = 1;
				enque(&que, x, y);
			}
		}
		else if (figure == 4) {
			for (int i = 0; i < 2; i++) {
				int x = X + ax[i];
				int y = Y + ay[i];
				if (visit[y][x] == 1) { continue; }
				visit[y][x] = 1;
				enque(&que, x, y);
			}
		}
		else if (figure == 5) {
			for (int i = 0; i < 2; i++) {
				int x = X + bx[i];
				int y = Y + by[i];
				if (visit[y][x] == 1) { continue; }
				visit[y][x] = 1;
				enque(&que, x, y);
			}
		}
		else if (figure == 6) {
			for (int i = 0; i < 2; i++) {
				int x = X + cx[i];
				int y = Y + cy[i];
				if (visit[y][x] == 1) { continue; }
				visit[y][x] = 1;
				enque(&que, x, y);
			}
		}
		else if (figure == 7) {
			for (int i = 0; i < 2; i++) {
				int x = X + dx[i];
				int y = Y + dy[i];
				if (visit[y][x] == 1) { continue; }
				visit[y][x] = 1;
				enque(&que, x, y);
			}
		}
		else if (figure == 0) {
			spot_x = X;
			spot_y = Y;
			break;
		}
	}
	int up = -1;
	int down = -1;
	int right = -1;
	int left = -1;
	for (int i = 0; i < 4; i++) {
		int a = spot_x + plusx[i];
		int b = spot_y + plusy[i];
		if (a < 0 || a >= C || b < 0 || b >= R) { continue; }
		if (i == 0) {//아래
			if (europe[b][a] == 1 || europe[b][a] == 3 || europe[b][a] == 5 || europe[b][a] == 6) {
				down = 1;
			}
		}
		else if (i == 1) {//위
			if (europe[b][a] == 1 || europe[b][a] == 3 || europe[b][a] == 4 || europe[b][a] == 7) {
				up = 1;
			}
		}
		else if (i == 2) {//왼쪽
			if (europe[b][a] == 2 || europe[b][a] == 3 || europe[b][a] == 4 || europe[b][a] == 5) {
				left = 1;
			}
		}
		else if (i == 3) {//오른쪽
			if (europe[b][a] == 2 || europe[b][a] == 3 || europe[b][a] == 6 || europe[b][a] == 7) {
				right = 1;
			}
		}
	}
	if (up == 1 && down == 1 && right == 1 && left == 1) { printf("%d %d +", spot_y+1, spot_x+1); }
	else if (up == 1 && down == 1 && right == -1 && left == -1) { printf("%d %d |", spot_y + 1, spot_x + 1); }
	else if (up == -1 && down == -1 && right == 1 && left == 1) { printf("%d %d -", spot_y + 1, spot_x + 1); }
	else if (up == -1 && down == 1 && right == 1 && left == -1) { printf("%d %d 1", spot_y + 1, spot_x + 1); }
	else if (up == 1 && down == -1 && right == 1 && left == -1) { printf("%d %d 2", spot_y + 1, spot_x + 1); }
	else if (up == 1 && down == -1 && right == -1 && left == 1) { printf("%d %d 3", spot_y + 1, spot_x + 1); }
	else if (up == -1 && down == 1 && right == -1 && left == 1) { printf("%d %d 4", spot_y + 1, spot_x + 1); }
}