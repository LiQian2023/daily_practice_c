#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>
//2026.12.31力扣网刷题
//560. 和为 K 的子数组——数组、哈希表、前缀和——中等
//给你一个整数数组 nums 和一个整数 k ，请你统计并返回 该数组中和为 k 的子数组的个数 。
//子数组是数组中元素的连续非空序列。
//示例 1：
//输入：nums = [1, 1, 1], k = 2
//输出：2
//示例 2：
//输入：nums = [1, 2, 3], k = 3
//输出：2
//提示：
//1 <= nums.length <= 2 * 10^4
//- 1000 <= nums[i] <= 1000
//- 10^7 <= k <= 10^7
typedef struct Hash {
	int key;
	int val;
}Hash;
Hash* Create(int n) {
	Hash* h = (Hash*)calloc(n, sizeof(Hash));
	assert(h);
	h[0].key = 0;
	h[0].val = 1;
	for (int i = 1; i < n; i++) {
		h[i].key = INT_MAX;
		h[i].val = -1;
	}
	return h;
}
int Find(Hash* h, int len, int x) {
	int key = abs(x % len);
	for (int i = 0; i < len && h[key].key != x && h[key].key != INT_MAX; i++) {
		key = (key + 1) % len;
	}
	return key;
}
void Push(Hash* h, int len, int x) {
	int key = Find(h, len, x);
	if (h[key].key == INT_MAX) {
		h[key].key = x;
		h[key].val = 1;
	}
	else {
		h[key].val += 1;
	}
}
int subarraySum(int* nums, int numsSize, int k) {
	int* prefix = (int*)calloc(numsSize + 1, sizeof(int));
	assert(prefix);
	Hash* h = Create(numsSize + 1);
	assert(h);
	int ans = 0;
	for (int i = 0; i < numsSize; i++) {
		prefix[i + 1] = prefix[i] + nums[i];
		int key = Find(h, numsSize + 1, prefix[i + 1] - k);
		if (h[key].key == (prefix[i + 1] - k) && h[key].val != -1) {
			ans += h[key].val;
		}
		Push(h, numsSize + 1, prefix[i + 1]);
	}
	free(prefix);
	free(h);
	return ans;
}