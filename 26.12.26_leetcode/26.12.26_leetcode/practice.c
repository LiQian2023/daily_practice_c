#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>

//2026.12.26力扣网刷题
//217. 存在重复元素——数组、哈希表、排序——简单
//给你一个整数数组 nums 。如果任一值在数组中出现 至少两次 ，返回 true ；如果数组中每个元素互不相同，返回 false 。
//示例 1：
//输入：nums = [1, 2, 3, 1]
//输出：true
//解释：
//元素 1 在下标 0 和 3 出现。
//示例 2：
//输入：nums = [1, 2, 3, 4]
//输出：false
//解释：
//所有元素都不同。
//示例 3：
//输入：nums = [1, 1, 1, 3, 3, 4, 3, 2, 4, 2]
//输出：true
//提示：
//1 <= nums.length <= 10^5
//- 10^9 <= nums[i] <= 10^9

bool containsDuplicate(int* nums, int numsSize) {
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
	bool ans = false;
	for (int i = 0; i < numsSize; i++) {
		int key = nums[i] - min;
		hash[key] += 1;
		if (hash[key] == 2) {
			ans = true;
			break;
		}
	}
	free(hash);
	return ans;
}