#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

//2026.12.17力扣网刷题
//442. 数组中重复的数据——数组、哈希表、排序——中等
//给你一个长度为 n 的整数数组 nums ，其中 nums 的所有整数都在范围[1, n] 内，且每个整数出现 最多两次 。请你找出所有出现 两次 的整数，并以数组形式返回。
//你必须设计并实现一个时间复杂度为 O(n) 且仅使用常量额外空间（不包括存储输出所需的空间）的算法解决此问题。
//示例 1：
//输入：nums = [4, 3, 2, 7, 8, 2, 3, 1]
//输出：[2, 3]
//示例 2：
//输入：nums = [1, 1, 2]
//输出：[1]
//示例 3：
//输入：nums = [1]
//输出：[]
//提示：
//n == nums.length
//1 <= n <= 10^5
//1 <= nums[i] <= n
//nums 中的每个元素出现 一次 或 两次

int* findDuplicates(int* nums, int numsSize, int* returnSize) {
	int max = nums[0], min = nums[0];
	for (int i = 0; i < numsSize; i++) {
		if (nums[i] > max) {
			max = nums[i];
		}
		else if (nums[i] < min) {
			min = nums[i];
		}
	}
	int size = max - min + 1;
	int* hash = (int*)calloc(size, sizeof(int));
	assert(hash);
	int n = 0;
	for (int i = 0; i < numsSize; i++) {
		int key = nums[i] - min;
		hash[key] += 1;
		if (hash[key] == 2) {
			n += 1;
		}
	}
	*returnSize = n;
	int* ans = (int*)calloc(n, sizeof(int));
	assert(ans);
	for (int i = 0, j = 0; i < size; i++) {
		if (hash[i] == 2) {
			ans[j] = i + min;
			j++;
		}
	}
	return ans;
}