#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

//2026.12.1力扣网刷题
//137. 只出现一次的数字 II——位运算、数组——中等
//给你一个整数数组 nums ，除某个元素仅出现 一次 外，其余每个元素都恰出现 三次 。请你找出并返回那个只出现了一次的元素。
//你必须设计并实现线性时间复杂度的算法且使用常数级空间来解决此问题。
//示例 1：
//输入：nums = [2, 2, 3, 2]
//输出：3
//示例 2：
//输入：nums = [0, 1, 0, 1, 0, 1, 99]
//输出：99
//提示：
//1 <= nums.length <= 3 * 10^4
//- 2^31 <= nums[i] <= 2^31 - 1
//nums 中，除某个元素仅出现 一次 外，其余每个元素都恰出现 三次

int singleNumber(int* nums, int numsSize) {
	unsigned int hash[32] = { 0 };
	for (int i = 0; i < numsSize; i++) {
		for (int j = 0; j < 32; j++) {
			int key = ((unsigned int)nums[i] >> j) & 1;
			hash[j] += key;
			hash[j] %= 3;
		}
	}
	unsigned int ans = 0;
	for (int i = 31; i >= 0; i--) {
		ans <<= 1;
		ans |= hash[i];
	}
	return ans;
}