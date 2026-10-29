/*
 * 题目：约数之王（S0522B1）
 * 思路：
 * 1. 枚举 1~n 中的每个数 i，用试除法统计它的约数个数：对每个候选因子 j（1<=j<=sqrt(i)），
 *    若 j 能整除 i，则 j 和 i/j 都是约数（j == i/j 时只算一个）。
 * 2. 枚举过程中记录"约数个数最多"的数；若有多个并列，因为 i 从小到大枚举，
 *    只有"严格大于"当前最大值时才更新，即可保证输出最小的那个。
 * 3. 输出该数及其约数个数。
 */
#include <bits/stdc++.h>
using namespace std;

int n;        // 上限
int bestNum;  // 约数个数最多的数
int bestCnt;  // 对应的约数个数（初始为 0，任何数的约数个数至少为 1，一定会被更新）

int main() {
    scanf("%d", &n);
    bestNum = 0;
    bestCnt = 0;
    // 1. 从小到大枚举每个数，统计约数个数
    for (int i = 1; i <= n; i++) {
        int cnt = 0;                    // i 的约数个数
        for (int j = 1; (long long)j * j <= i; j++) {  // 试除法，只需枚举到 sqrt(i)
            if (i % j == 0) {
                cnt++;                  // j 是约数
                if (j != i / j) cnt++;  // i/j 也是约数（j 与 i/j 相同时只算一次）
            }
        }
        // 2. 只有严格更大才更新，保证并列时取最小的数
        if (cnt > bestCnt) {
            bestCnt = cnt;
            bestNum = i;
        }
    }
    // 3. 输出结果
    printf("%d %d\n", bestNum, bestCnt);
    return 0;
}
