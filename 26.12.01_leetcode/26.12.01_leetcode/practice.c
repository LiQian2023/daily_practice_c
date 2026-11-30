#include <stdio.h>
#include <stdlib.h>


//2026.12.01力扣网刷题
//435. 无重叠区间——贪心、数组、动态规划、排序——中等
//给定一个区间的集合 intervals ，其中 intervals[i] = [starti, endi] 。返回 需要移除区间的最小数量，使剩余区间互不重叠 。
//注意 只在一点上接触的区间是 不重叠的。例如[1, 2] 和[2, 3] 是不重叠的。
//示例 1:
//输入: intervals = [[1, 2], [2, 3], [3, 4], [1, 3]]
//输出 : 1
//解释 : 移除[1, 3] 后，剩下的区间没有重叠。
//示例 2 :
//输入 : intervals = [[1, 2], [1, 2], [1, 2]]
//输出 : 2
//解释 : 你需要移除两个[1, 2] 来使剩下的区间没有重叠。
//示例 3 :
//输入 : intervals = [[1, 2], [2, 3]]
//输出 : 0
//解释 : 你不需要移除任何区间，因为它们已经是无重叠的了。
//提示 :
//1 <= intervals.length <= 10^5
//intervals[i].length == 2
//- 5 * 10^4 <= starti < endi <= 5 * 10^4

int cmp(const void* p1, const void* p2) {
	int* a = *(int**)p1, * b = *(int**)p2;
	if (a[0] == b[0]) {
		return a[1] - b[1];
	}
	return a[0] - b[0];
}
int eraseOverlapIntervals(int** intervals, int intervalsSize, int* intervalsColSize) {
	qsort(intervals, intervalsSize, sizeof(intervals[0]), cmp);
	int ans = 0;
	int left = intervals[0][0], right = intervals[0][1];
	for (int i = 1; i < intervalsSize; i++) {
		int l = intervals[i][0], r = intervals[i][1];
		if (l < right) {
			ans += 1;
			if (right > r) {
				right = r;
			}
		}
		else {
			right = r;
		}
	}
	return ans;
}