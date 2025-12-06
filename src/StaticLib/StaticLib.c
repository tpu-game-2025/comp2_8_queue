#define WIN32_LEAN_AND_MEAN             // Windows ヘッダーからほとんど使用されていない部分を除外する
#include "Windows.h"                    // Windows API の機能定義
#include <stdlib.h>

#include "../include/lib_func.h"


// mem_size の容量でキュー用のメモリを確保する
void initialize(QUEUE* q, size_t mem_size){
	if (q == NULL) return;

	q->memory_begin = (int*)malloc(mem_size);
	q->memory_end = q->memory_begin + mem_size / sizeof(int);
	q->head = q->memory_begin;
	q->tail = q->memory_begin;
}


// 確保したメモリを解放する
void finalize(QUEUE* q){
	if (q == NULL) return;

	free(q->memory_begin);

	q->memory_begin = NULL;
	q->memory_end = NULL;
	q->head = NULL;
	q->tail = NULL;
}


// valの値をキューに入れる。実行の成否を返す
bool enqueue(QUEUE* q, int val){
	// ToDo: valのデータをキューに追加します
	// 上手くいかない場合にはfalseを返します
	// メモリを使い切ったら先頭アドレスに戻って追加して下さい
	// どちらかがなければ失敗
	if (q == NULL || q->memory_begin == NULL) return false;

	int max_counts = getMaxCount(q);
	if (max_counts == 0) return false;
	// 空きがなければ失敗
	if (countQueueableElements(q) <= 0) return false;
	// headの位置にvalを入れる。headは次の位置へ
	*(q->head) = val;
	q->head++;
	// メモリを使い切ったら先頭へ
	if (q->head >= q->memory_end) q->head = q->memory_begin;
	// 成功
	return true;
}


// addrから始まるnum個の整数をキューに入れる。実行の成否を返す
bool enqueue_array(QUEUE* q, int* addr, int num){
	// ToDo: addrからnum個のデータをキューに追加します
	// 上手くいかない場合にはfalseを返します
	// メモリを使い切ったら先頭アドレスに戻って追加して下さい
	// なければ失敗
	if (q == NULL || q->memory_begin == NULL || addr == NULL) return false;
	// 0個や負の数なら0を返す。{ NULLチェック用 }
	if (num <= 0) return false;
	// 追加したい分の空きがなければ失敗
	if (countQueueableElements(q) < num) return false;
	// キューに一つずつ追加 { 失敗したらfalse }
	for (int i = 0; i < num; i++) if (!enqueue(q, addr[i])) return false;
	// 成功
	return true;
}

// キューから一つの要素を取り出す(不具合時は0を返す)
int dequeue(QUEUE* q){
	// ToDo: 先頭のデータを返します
	// なければ終了
	if (q == NULL || q->memory_begin == NULL) return 0;
	// 空なら終了
	if (isEmpty(q)) return 0;
	// tailの位置の値を取り出す。tailを進める
	int val = *(q->tail);
	q->tail++;
	// 末尾に達したら先頭へ
	if (q->tail >= q->memory_end)
		q->tail = q->memory_begin;
	// 成功。取り出せた値を返す
	return val;
}

// addrにキューからnumの要素を取り出す。取り出せた個数を返す
int dequeue_array(QUEUE* q, int* addr, int num)
{
	// ToDo: 先頭からnum個のデータをaddrに格納します
	// なければ終了
	if (q == NULL || q->memory_begin == NULL || addr == NULL) return 0;
	// 0個や負の数は0を返す。{ NULLチェック用 }
	if (num <= 0) return 0;
	// 取り出せた数をカウントする
	int cnt = 0;
	for (; cnt < num; cnt++) { // for文内での初期化を省略
		if (isEmpty(q)) break;  // キューが空なら終了
		addr[cnt] = dequeue(q); // 取り出した一つをaddr[cnt]へ格納
	}
	// 取り出せた個数を返す
	return cnt;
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
