#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

//2026.12.30力扣网刷题
//2053. 数组中第 K 个独一无二的字符串——中级工程师、数组、哈希表、字符串、计数、第64场双周赛——简单
//独一无二的字符串 指的是在一个数组中只出现过 一次 的字符串。
//给你一个字符串数组 arr 和一个整数 k ，请你返回 arr 中第 k 个 独一无二的字符串 。如果 少于 k 个独一无二的字符串，那么返回 空字符串 "" 。
//注意，按照字符串在原数组中的 顺序 找到第 k 个独一无二字符串。
//示例 1:
//输入：arr = ["d", "b", "c", "b", "c", "a"], k = 2
//输出："a"
//解释：
//arr 中独一无二字符串包括 "d" 和 "a" 。
//"d" 首先出现，所以它是第 1 个独一无二字符串。
//"a" 第二个出现，所以它是 2 个独一无二字符串。
//由于 k == 2 ，返回 "a" 。
//示例 2:
//输入：arr = ["aaa", "aa", "a"], k = 1
//输出："aaa"
//解释：
//arr 中所有字符串都是独一无二的，所以返回第 1 个字符串 "aaa" 。
//示例 3：
//输入：arr = ["a", "b", "a"], k = 3
//输出：""
//解释：
//唯一一个独一无二字符串是 "b" 。由于少于 3 个独一无二字符串，我们返回空字符串 "" 。
//提示：
//1 <= k <= arr.length <= 1000
//1 <= arr[i].length <= 5
//arr[i] 只包含小写英文字母。
typedef struct Hash {
	char* key;
	int num;
	int i;
}Hash;
Hash* Create(int n) {
	Hash* h = (Hash*)calloc(n, sizeof(Hash));
	assert(h);
	for (int i = 0; i < n; i++) {
		h[i].key = NULL;
		h[i].num = 0;
	}
	return h;
}
int Find(Hash* h, int len, char* target) {
	int key = 0;
	while (key < len && h[key].key && strcmp(target, h[key].key) != 0) {
		key += 1;
	}
	if (key == len) {
		return -1;
	}
	return key;
}
void Push(Hash* h, int key, char* str, int index) {
	int size = strlen(str);
	h[key].key = (char*)calloc(size + 1, sizeof(char));
	assert(h[key].key);
	strncpy(h[key].key, str, size);
	h[key].num = 1;
	h[key].i = index;
}
void Destroy(Hash** h, int len) {
	for (int i = 0; i < len; i++) {
		if ((*h)[i].key) {
			free((*h)[i].key);
			(*h)[i].key = NULL;
		}
	}
	free(*h);
	*h = NULL;
}
char* kthDistinct(char** arr, int arrSize, int k) {
	Hash* h = Create(arrSize);
	for (int i = 0; i < arrSize; i++) {
		int key = Find(h, arrSize, arr[i]);
		if (h[key].key == NULL) {
			Push(h, key, arr[i], i);
		}
		else {
			h[key].num += 1;
		}
	}
	int ans = 0;
	int n = 0;
	for (int i = 0; i < arrSize && n < k; i++) {
		if (h[i].num == 1) {
			n += 1;
			ans = h[i].i;
		}
	}
	Destroy(&h, arrSize);
	return n == k ? arr[ans] : "";
}