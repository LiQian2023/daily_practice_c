#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

//2026.12.08力扣网刷题
//168. Excel 表列名称——数学、字符串——简单
//给你一个整数 columnNumber ，返回它在 Excel 表中相对应的列名称。
//例如：
//A -> 1
//B -> 2
//C -> 3
//...
//Z -> 26
//AA -> 27
//AB -> 28
//...
//示例 1：
//输入：columnNumber = 1
//输出："A"
//示例 2：
//输入：columnNumber = 28
//输出："AB"
//示例 3：
//输入：columnNumber = 701
//输出："ZY"
//示例 4：
//输入：columnNumber = 2147483647
//输出："FXSHRXW"
//提示：
//1 <= columnNumber <= 2^31 - 1

char* convertToTitle(int columnNumber) {
    int n = columnNumber;
    char* ans = (char*)calloc(8, sizeof(char));
    assert(ans);
    int size = 0;
    while (n) {
        int num = (n - 1) % 26;
        ans[size++] = num + 'A';
        n = (n - 1) / 26;
    }
    for (int l = 0, r = size - 1; l < r; l++, r--) {
        char tmp = ans[l];
        ans[l] = ans[r];
        ans[r] = tmp;
    }
    return ans;
}