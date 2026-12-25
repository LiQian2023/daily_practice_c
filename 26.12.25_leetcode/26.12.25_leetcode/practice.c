#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

//2026.12.25力扣网刷题
//169. 多数元素——数组、哈希表、分治、计数、排序、摩尔投票算法——简单
//给定一个大小为 n 的数组 nums ，返回其中的多数元素。多数元素是指在数组中出现次数 大于 ⌊ n / 2 ⌋ 的元素。
//你可以假设数组是非空的，并且给定的数组总是存在多数元素。
//示例 1：
//输入：nums = [3, 2, 3]
//输出：3
//示例 2：
//输入：nums = [2, 2, 1, 1, 1, 2, 2]
//输出：2
//提示：
//n == nums.length
//1 <= n <= 5 * 10^4
//- 10^9 <= nums[i] <= 10^9
//输入保证数组中一定有一个多数元素。
//进阶：尝试设计时间复杂度为 O(n)、空间复杂度为 O(1) 的算法解决此问题。

int majorityElement(int* nums, int numsSize) {
	int max = nums[0], min = nums[0];
	for (int i = 0; i < numsSize; i++) {
		if (max < nums[i]) {
			max = nums[i];
		}
		else if (min > nums[i]) {
			min = nums[i];
		}
	}
	int size = max - min + 1;
	int* hash = (int*)calloc(size, sizeof(int));
	assert(hash);
	int res[2] = { 0 };
	for (int i = 0; i < numsSize; i++) {
		int key = nums[i] - min;
		hash[key] += 1;
		if (hash[key] > res[0]) {
			res[0] = hash[key];
			res[1] = nums[i];
		}
	}
	free(hash);
	return res[1];
}