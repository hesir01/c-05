/*
 * 题目：平均分以下（S0522B3）
 * 思路：
 * 1. 成绩是实数（最多两位小数），为避免浮点误差，把每个成绩乘 100 转成整数
 *    （单位：百分之一分）来处理。例如 85.50 -> 8550。
 * 2. 所有成绩之和用 long long 存（最多 10^5 * 10000 = 10^9，不会溢出）。
 * 3. 统计低于平均分的人数：第 i 人成绩 h_i 低于平均分 sum/n 等价于 h_i * n < sum，
 *    用整数乘法比较，完全精确（h_i*n 最大约 10^14，long long 足够）。
 * 4. 平均分输出：avg = sum / (100 * n)，用 printf("%.2f") 保留 2 位小数。
 */
#include <bits/stdc++.h>
using namespace std;

int n;                  // 人数
long long scoreH[100005]; // 每人的成绩（单位：百分之一分）
long long sumH = 0;     // 成绩总和（百分之一分）
long long belowCnt = 0; // 低于平均分的人数
string token;           // 临时读入的成绩字符串

// 把形如 "85.50"、"60"、"7.5" 的成绩字符串转成"百分之一分"整数
long long parseScore(const string &t) {
    long long zheng = 0, xiao = 0; // 整数部分、小数部分
    int len = t.length();
    int i = 0;
    while (i < len && t[i] != '.') { // 解析小数点前的整数部分
        zheng = zheng * 10 + (t[i] - '0');
        i++;
    }
    if (i < len && t[i] == '.') {    // 解析小数部分（最多两位，不足则补 0）
        int cnt = 0;
        for (i = i + 1; i < len; i++) {
            xiao = xiao * 10 + (t[i] - '0');
            cnt++;
        }
        while (cnt < 2) { xiao = xiao * 10; cnt++; }
    }
    return zheng * 100 + xiao;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        cin >> token;
        scoreH[i] = parseScore(token); // 1. 读取并转成百分之一分
        sumH += scoreH[i];             // 2. 累加总和
    }
    // 3. 统计低于平均分的人数：h * n < sum 等价于 h < sum / n
    for (int i = 0; i < n; i++) {
        if (scoreH[i] * (long long)n < sumH) belowCnt++;
    }
    // 4. 输出平均分（保留 2 位小数）和人数
    double avg = (double)sumH / 100.0 / n;
    printf("%.2f %lld\n", avg, belowCnt);
    return 0;
}
