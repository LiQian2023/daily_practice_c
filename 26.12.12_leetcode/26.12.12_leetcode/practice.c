#include <stdio.h>

//2026.12.12力扣网刷题
//面试题 17.04.消失的数字——位运算、数组、哈希表、数字、排序——简单
//数组nums包含从0到n的所有整数，但其中缺了一个。请编写代码找出那个缺失的整数。你有办法在O(n)时间内完成吗？
//注意：本题相对书上原题稍作改动
//示例 1：
//输入：[3, 0, 1]
//输出：2
//示例 2：
//输入：[9, 6, 4, 2, 3, 5, 7, 0, 1]
//输出：8

int missingNumber(int* nums, int numsSize) {
	int a = 0, s = numsSize;
	for (int i = 0; i < numsSize; i++) {
		a += nums[i];
		s += i;
	}
	return s - a;
}