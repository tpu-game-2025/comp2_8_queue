#define WIN32_LEAN_AND_MEAN             // Windows ヘッダーからほとんど使用されていない部分を除外する
#include "Windows.h"                    // Windows API の機能定義
#include <stdlib.h>

#include "../include/lib_func.h"


// ポインタを次に進め、memory_end に達したら memory_begin に戻す
int* next_pointer(QUEUE* q, int* ptr)
{
	// ptr をインクリメント (次に進める)
	ptr++;

	// memory_end に達したら memory_begin に戻す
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

	// 次の tail の位置を計算
	int* next_tail = next_pointer(q, q->tail);

	// 満杯チェック: 次の tail が head に追いつくか？ (一つ空きを残す方式)
	if (next_tail == q->head) {
		return false; // 満杯
	}

	// データを現在の tail 位置に書き込む
	*(q->tail) = val;

	// tail を更新
	q->tail = next_tail;

	return true;
}

// addrから始まるnum個の整数をキューに入れる。実行の成否を返す
bool enqueue_array(QUEUE* q, int* addr, int num)
{
	if (q == NULL || addr == NULL || num <= 0) return false;

	int queueable = countQueueableElements(q); // 最大格納可能数
	int current_count = countQueuedElements(q); // 現在の要素数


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
	// 実際に取り出せた個数を返す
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
