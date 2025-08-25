#include<stdio.h>
#define MAX_SIZE 50000
typedef struct {
	int data[MAX_SIZE];
	int size;
} Heap;
void initHeap(Heap* heap) {
	heap->size = 0;
}
void insertmax(Heap* heap, int value) {
	if (heap->size >= MAX_SIZE) {
		printf("Heap is full!\n");
		return;
	}
	int i = heap->size++;
	heap->data[i] = value;
	while (i != 0 && heap->data[(i - 1) / 2] < heap->data[i]) {
		int temp = heap->data[i];
		heap->data[i] = heap->data[(i - 1) / 2];
		heap->data[(i - 1) / 2] = temp;
		i = (i - 1) / 2;
	}
}
int extractmax(Heap* heap) {
	int max = heap->data[0];
	heap->data[0] = heap->data[--heap->size];
	int i = 0;
	while (1) {
		int left = 2 * i + 1;
		int right = 2 * i + 2;
		int largest = i;
		if (left<heap->size && heap->data[left]>heap->data[largest])
			largest = left;
		if (right<heap->size && heap->data[right]>heap->data[largest])
			largest = right;
		if (largest == i)
			break;
		int temp = heap->data[i];
		heap->data[i] = heap->data[largest];
		heap->data[largest] = temp;
		i = largest;
	}
	return max;
}
void insertmin(Heap* heap, int value) {
	if (heap->size >= MAX_SIZE) {
		return;
	}
	int i = heap->size++;
	heap->data[i] = value;
	while (i != 0 && heap->data[(i - 1) / 2] > heap->data[i]) {
		int temp = heap->data[i];
		heap->data[i] = heap->data[(i - 1) / 2];
		heap->data[(i - 1) / 2] = temp;
		i = (i - 1) / 2;
	}
}
int extractmin(Heap* heap) {
	int min = heap->data[0];
	heap->data[0] = heap->data[--heap->size];
	int i = 0;
	while (1) {
		int left = 2 * i + 1;
		int right = 2 * i + 2;
		int smallest = i;
		if (left < heap->size && heap->data[left] < heap->data[smallest])
			smallest = left;
		if (right < heap->size && heap->data[right] < heap->data[smallest])
			smallest = right;
		if (smallest == i)
			break;
		int temp = heap->data[i];
		heap->data[i] = heap->data[smallest];
		heap->data[smallest] = temp;
		i = smallest;
	}
	return min;
}
int main() {
	Heap maxh;//아래
	initHeap(&maxh);
	Heap minh;//위
	initHeap(&minh);
	int N;
	scanf("%d", &N);
	for (int i = 0; i < N; i++) {
		int insert;
		scanf("%d", &insert);
		if (maxh.size <= minh.size) {//maxh의 사이즈는 minh사이즈 이상
			insertmax(&maxh, insert);
			if (maxh.data[0] > minh.data[0] && minh.size != 0) {
				int temp1 = maxh.data[0];
				int temp2 = minh.data[0];
				extractmax(&maxh);
				extractmin(&minh);
				insertmax(&maxh, temp2);
				insertmin(&minh, temp1);
			}
		}
		else {
			insertmin(&minh, insert);
			if (minh.data[0] < maxh.data[0]) {
				int temp1 = maxh.data[0];
				int temp2 = minh.data[0];
				extractmax(&maxh);
				extractmin(&minh);
				insertmax(&maxh, temp2);
				insertmin(&minh, temp1);
			}
		}
		printf("%d\n", maxh.data[0]);
	}
}
//디버그: 항상 0이랑 끝은 예외가 있는지 주의깊게 봐야한다
//그냥 옮기는 방식은 편향된 수가 지속적으로 입력되면 균형이 안맞게 되므로 교환방식으로 해야한다