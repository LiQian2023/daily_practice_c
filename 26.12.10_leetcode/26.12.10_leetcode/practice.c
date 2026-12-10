#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

//2026.12.10力扣网刷题
//2295. 替换数组中的元素——资深工程师、数组、哈希表、模拟、第296场周赛——中等
//给你一个下标从 0 开始的数组 nums ，它包含 n 个 互不相同 的正整数。请你对这个数组执行 m 个操作，在第 i 个操作中，你需要将数字 operations[i][0] 替换成 operations[i][1] 。
//题目保证在第 i 个操作中：
//operations[i][0] 在 nums 中存在。
//operations[i][1] 在 nums 中不存在。
//请你返回执行完所有操作后的数组。
//示例 1：
//输入：nums = [1, 2, 4, 6], operations = [[1, 3], [4, 7], [6, 1]]
//输出：[3, 2, 7, 1]
//解释：我们对 nums 执行以下操作：
//- 将数字 1 替换为 3 。nums 变为[3, 2, 4, 6] 。
//- 将数字 4 替换为 7 。nums 变为[3, 2, 7, 6] 。
//- 将数字 6 替换为 1 。nums 变为[3, 2, 7, 1] 。
//返回最终数组[3, 2, 7, 1] 。
//示例 2：
//输入：nums = [1, 2], operations = [[1, 3], [2, 1], [3, 2]]
//输出：[2, 1]
//解释：我们对 nums 执行以下操作：
//- 将数字 1 替换为 3 。nums 变为[3, 2] 。
//- 将数字 2 替换为 1 。nums 变为[3, 1] 。
//- 将数字 3 替换为 2 。nums 变为[2, 1] 。
//返回最终数组[2, 1] 。
//提示：
//n == nums.length
//m == operations.length
//1 <= n, m <= 10^5
//nums 中所有数字 互不相同 。
//operations[i].length == 2
//1 <= nums[i], operations[i][0], operations[i][1] <= 10^6
//在执行第 i 个操作时，operations[i][0] 在 nums 中存在。
//在执行第 i 个操作时，operations[i][1] 在 nums 中不存在。
typedef struct Hash {
	int value;
	int pi;
}Hash;
Hash* Create(int len) {
	Hash* h = (Hash*)calloc(len, sizeof(Hash));
	assert(h);
	for (int i = 0; i < len; i++) {
		h[i].value = -1;
		h[i].pi = -1;
	}
	return h;
}
int getKey(Hash* h, int len, int x) {
	int key = x % len;
	while (h[key].value != -1 && h[key].value != x) {
		key = (key + 1) % len;
	}
	return key;
}
void Record(Hash* h, int len, int x, int pi) {
	int key = getKey(h, len, x);
	h[key].value = x;
	h[key].pi = pi;
}
int Find(Hash* h, int len, int x) {
	int key = x % len;
	while (h[key].value != x) {
		key = (key + 1) % len;
	}
	return key;
}
void Renew(Hash* h, int len, int x, int value) {
	int key = Find(h, len, x);
	int pi = h[key].pi;
	h[key].value = -1;
	h[key].pi = -1;
	key = getKey(h, len, value);
	h[key].value = value;
	h[key].pi = pi;
}
void Destroy(Hash** h, int len) {
	free(*h);
	*h = NULL;
}
int* arrayChange(int* nums, int numsSize, int** operations, int operationsSize, int* operationsColSize, int* returnSize) {
	int* ans = (int*)calloc(numsSize, sizeof(int));
	assert(ans);
	*returnSize = numsSize;
	int size = 1000001;
	Hash* h = Create(size);

	for (int i = 0; i < numsSize; i++) {
		Record(h, size, nums[i], i);
		ans[i] = nums[i];
	}
	for (int i = 0; i < operationsSize; i++) {
		int key = operations[i][0], value = operations[i][1];
		Renew(h, size, key, value);
	}
	for (int i = 0; i < size; i++) {
		int pi = h[i].pi;
		if (pi != -1) {
			ans[pi] = h[i].value;
		}
	}
	Destroy(&h, size);
	return ans;
}