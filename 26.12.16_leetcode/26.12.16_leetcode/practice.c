#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>


//2026.12.16力扣网刷题
//299. 猜数字游戏——哈希表、字符串、计数——中等
//你在和朋友一起玩 猜数字（Bulls and Cows）游戏，该游戏规则如下：
//写出一个秘密数字，并请朋友猜这个数字是多少。朋友每猜测一次，你就会给他一个包含下述信息的提示：
//猜测数字中有多少位属于数字和确切位置都猜对了（称为 "Bulls"，公牛），
//有多少位属于数字猜对了但是位置不对（称为 "Cows"，奶牛）。也就是说，这次猜测中有多少位非公牛数字可以通过重新排列转换成公牛数字。
//给你一个秘密数字 secret 和朋友猜测的数字 guess ，请你返回对朋友这次猜测的提示。
//提示的格式为 "xAyB" ，x 是公牛个数， y 是奶牛个数，A 表示公牛，B 表示奶牛。
//请注意秘密数字和朋友猜测的数字都可能含有重复数字。
//示例 1：
//输入：secret = "1807", guess = "7810"
//输出："1A3B"
//解释：数字和位置都对（公牛）用 '|' 连接，数字猜对位置不对（奶牛）的采用斜体加粗标识。
//"1807"
//  |
//"7810"
//示例 2：
//输入：secret = "1123", guess = "0111"
//输出："1A1B"
//解释：数字和位置都对（公牛）用 '|' 连接，数字猜对位置不对（奶牛）的采用斜体加粗标识。
//"1123"        "1123"
//  |      or     |
//"0111"        "0111"
//  0  1 1 1
// -1 -1 1 1
//注意，两个不匹配的 1 中，只有一个会算作奶牛（数字猜对位置不对）。通过重新排列非公牛数字，其中仅有一个 1 可以成为公牛数字。
//提示：
//1 <= secret.length, guess.length <= 1000
//secret.length == guess.length
//secret 和 guess 仅由数字组成
int getLen(int x) {
	int n = 0;
	while (x) {
		n += 1;
		x /= 10;
	}
	return n ? n : 1;
}
void int_to_str(char* ans, int x, int* i) {
	int len = *i;
	if (x) {
		while (x) {
			ans[len] = x % 10 + '0';
			len += 1;
			x /= 10;
		}
		for (int l = *i, r = len - 1; l < r; l++, r--) {
			char tmp = ans[l];
			ans[l] = ans[r];
			ans[r] = tmp;
		}
	}
	else {
		ans[len++] = '0';
	}
	*i = len;
}
char* getHint(char* secret, char* guess) {
	int hash[10] = { 0 };
	int a = 0, n = strlen(secret), b = 0;
	for (int i = 0; i < n; i++) {
		hash[secret[i] - '0'] += 1;
	}
	for (int i = 0; i < n; i++) {
		int key = guess[i] - '0';
		if (secret[i] == guess[i]) {
			a += 1;
			hash[key] -= 1;
		}
	}
	for (int i = 0; i < n; i++) {
		int key = guess[i] - '0';
		if (secret[i] != guess[i] && hash[key]) {
			b += 1;
			hash[key] -= 1;
		}
	}
	int size = 3;
	size += getLen(a);
	size += getLen(b);
	char* ans = (char*)calloc(size, sizeof(char));
	assert(ans);
	int i = 0;
	int_to_str(ans, a, &i);
	ans[i++] = 'A';
	int_to_str(ans, b, &i);
	ans[i++] = 'B';
	return ans;
}