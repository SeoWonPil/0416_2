#include <stdio.h>
#include <stdlib.h>

#include "arrayList.h"

arrayList* createArrayList(int size) {
	arrayList* al;
	al = (arrayList*)malloc(sizeof(arrayList));
	if (al == NULL) {
		return NULL;
	}

	al->data = (elementArrayList*)malloc(sizeof(elementArrayList) * size);
	if (al->data == NULL) {
		free(al);
		return NULL;
	}
	al->size = 0;
	al->capacity = size;

	return al;
}

void destroyArrayList(arrayList* al) {
	free(al->data);
	free(al);
}

int isEmptyArrayList(arrayList* al) {
	if (al->size == 0) {
		return 1;
	}
	else {
		return 0;
	}
}

int isFullArrayList(arrayList* al) {
	if (al->size == al->capacity) {
		return 1;
	}
	else {
		return 0;
	}
}

int sizeArrayList(arrayList* al) {
	return al->size;
}

int insertArrayList(arrayList* al,
	int pos, elementArrayList item) {
	if (pos < 0 || pos > al->size) {
		return 0;
	}

	//추가된 부분
	if (isFullArrayList(al)) {
		if (!resizeArrayList(al)) {
			return 0;	// realloc 실패
		}
	}

	for (int i = al->size - 1; i >= pos; i--) {
		al->data[i + 1] = al->data[i];
	}

	al->data[pos] = item;
	al->size++;

	return 1;
}

elementArrayList deleteArrayList(
	arrayList* al, int pos) {
	if (pos < 0 || pos > al->size - 1) {
		return 0;
	}

	elementArrayList item = al->data[pos];

	for (int i = pos; i < al->size - 1; i++) {
		al->data[i] = al->data[i + 1];
	}

	al->size--;

	return item;
}

int initArrayList(arrayList* al) {
	for (int i = al->size - 1; i >= 0; i--) {
		deleteArrayList(al, i);
	}
	return 1;
}

elementArrayList getItemArrayList(
	arrayList* al, int pos) {
	return al->data[pos];
}

int replaceItemArrayList(arrayList* al,
	int pos, elementArrayList item) {
	if (pos < 0 || pos > al->size - 1) {
		return 0;
	}

	al->data[pos] = item;

	return 1;
}

void printArrayList(arrayList* al) {
	printf("순차 리스트 : ");

	for (int i = 0; i < al->size; i++) {
		printf("[%d : %d] ", i, al->data[i]);
	}
}

// 함수 추가
int resizeArrayList(arrayList* al) {
	int newCapacity = al->capacity * 2;

	elementArrayList* newData = (elementArrayList*)realloc(
		al->data,
		sizeof(elementArrayList) * newCapacity
	);

	if (newData == NULL) {
		return 0; // 실패
	}
	al->data = newData;
	al->capacity = newCapacity;

	return 1;	// 성공
}