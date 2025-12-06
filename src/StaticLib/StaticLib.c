#define WIN32_LEAN_AND_MEAN             // Windows ヘッダーからほとんど使用されていない部分を除外する
#include "Windows.h"                    // Windows API の機能定義
#include <stdlib.h>

#include "../include/lib_func.h"


int* next_pointer(QUEUE* q, int* ptr)
{

	ptr++;

	if (ptr == q->memory_end) {
		return q->memory_begin;
	}
	return ptr;
}

// mem_size の容量でキュー用のメモリを確保する
void initialize(QUEUE* q, size_t mem_size)
{
	if (q == NULL) return;

	q->memory_begin = (int*)malloc(mem_size);
	q->memory_end = q->memory_begin + mem_size / sizeof(int);
	q->head = q->memory_begin;
	q->tail = q->memory_begin;
}


// 確保したメモリを解放する
void finalize(QUEUE* q)
{
	if (q == NULL) return;

	free(q->memory_begin);

	q->memory_begin = NULL;
	q->memory_end = NULL;
	q->head = NULL;
	q->tail = NULL;
}


// valの値をキューに入れる。実行の成否を返す
bool enqueue(QUEUE* q, int val)
{
	if (q == NULL) return false;
	int* next_tail = next_pointer(q, q->tail);

	if (next_tail == q->head) {
		return false;
	}

	*(q->tail) = val;

	q->tail = next_tail;
	return true;
}


// addrから始まるnum個の整数をキューに入れる。実行の成否を返す
bool enqueue_array(QUEUE* q, int* addr, int num)
{
	if (q == NULL || addr == NULL || num <= 0) return false;

	int queueable = countQueueableElements(q); 
	int current_count = countQueuedElements(q);


	if ((long long)current_count + num > queueable) {
		return false;
	}


	for (int i = 0; i < num; i++)
	{

		*(q->tail) = addr[i];

		q->tail = next_pointer(q, q->tail);
	}
	return true;
}

// キューから一つの要素を取り出す(不具合時は0を返す)
int dequeue(QUEUE* q)
{
	if (q == NULL) return 0;


	if (q->head == q->tail)
	{
		return 0;
	}


	int val = *(q->head);


	q->head++;

	if (q->head == q->memory_end)
	{
		q->head = q->memory_begin;
	}
	return val;
}

// addrにキューからnumの要素を取り出す。取り出せた個数を返す
int dequeue_array(QUEUE* q, int* addr, int num)
{
	if (q == NULL || addr == NULL || num <= 0) return 0;
	int count = 0;
	for (int i = 0; i < num; i++)
	{

		if (q->head == q->tail) {
			break;
		}


		addr[i] = *(q->head);


		q->head++;

		if (q->head == q->memory_end) {
			q->head = q->memory_begin;
		}

		count++;
	}
	return count;
}

// キューが空かどうかを調べる
bool isEmpty(const QUEUE* q)
{
	if (q == NULL) return false;

	return q->head == q->tail;
}

static int getMaxCount(const QUEUE* q)
{
	if (q == NULL || q->memory_begin == NULL) return 0;

	return (int)(q->memory_end - q->memory_begin);
}

// 挿入されたデータ数を得る
int countQueuedElements(const QUEUE* q)
{
	if (q == NULL || q->memory_begin == NULL) return 0;

	int max_counts = getMaxCount(q);
	return (q->head + max_counts - q->tail) % max_counts;
}

// 挿入可能なデータ数を得る
int countQueueableElements(const QUEUE* q)
{
	return getMaxCount(q) - countQueuedElements(q) - 1;
}
