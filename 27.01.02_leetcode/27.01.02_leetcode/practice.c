#include <stdio.h>
#include <string.h>
#include <ctype.h>

//2027.01.02力扣网刷题
//1796. 字符串中第二大的数字——中级工程师、哈希表、字符串、第48场双周赛——简单
//给你一个混合字符串 s ，请你返回 s 中 第二大 的数字，如果不存在第二大的数字，请你返回 - 1 。
//混合字符串 由小写英文字母和数字组成。
//示例 1：
//输入：s = "dfa12321afd"
//输出：2
//解释：出现在 s 中的数字包括[1, 2, 3] 。第二大的数字是 2 。
//示例 2：
//输入：s = "abc1111"
//输出： - 1
//解释：出现在 s 中的数字只包含[1] 。没有第二大的数字。
//提示：
//1 <= s.length <= 500
//s 只包含小写英文字母和（或）数字。

int secondHighest(char* s) {
	int hash[10] = { 0 };
	for (int i = 0; s[i]; i++) {
		if (isdigit(s[i])) {
			hash[s[i] - '0'] += 1;
		}
	}
	int ans = -1;
	for (int i = 9, n = 0; i >= 0; i--) {
		if (hash[i]) {
			n += 1;
			if (n == 2) {
				ans = i;
				break;
			}
		}
	}
	return ans;
}