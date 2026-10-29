/*
 * 题目：账本平摊（S0522C2）
 * 思路：
 * 1. 高精度加法：每笔金额最多 100 位，n 最多 1000 笔，总和最多约 103 位。
 *    把每个数当字符串读入，逐位相加（从低位到高位，进位）。
 * 2. 高精度除以低精度（除数 n 是普通整数）：从最高位开始，逐位"余数*10+当前位"，
 *    商的当前位 = 余数 / n，更新余数 = 余数 % n。
 * 3. 商去掉前导零输出（若商为 0 输出 0），第二行输出余数。
 */
#include <bits/stdc++.h>
using namespace std;

int n;                  // 笔数（也是除数）
string s;               // 临时读入的金额字符串
int sum[150];           // 总和的各位数字，sum[0] 是个位（低位在前）
int sumLen = 1;         // 总和的有效位数（至少 1）
int quotient[150];      // 商的各位数字（高位在前生成，最后反转输出）
long long remainderVal; // 除法过程中的余数

int main() {
    scanf("%d", &n);
    // 1. 高精度累加：sum = 所有金额之和
    for (int t = 0; t < n; t++) {
        cin >> s;
        int len = s.length();
        if (len > sumLen) sumLen = len; // 扩展总和长度
        for (int i = 0; i < len; i++) {
            // 字符串第 i 位对应总和的第 len-1-i 位（低位在下标 0）
            sum[len - 1 - i] += s[i] - '0';
        }
        // 2. 逐位处理进位
        for (int i = 0; i < sumLen; i++) {
            if (sum[i] >= 10) {
                sum[i] -= 10;
                sum[i + 1]++;
            }
        }
        while (sum[sumLen] > 0) sumLen++; // 进位可能使总长增加
    }
    // 3. 高精度除以低精度 n：从最高位往低位做
    remainderVal = 0;
    for (int i = sumLen - 1; i >= 0; i--) {
        remainderVal = remainderVal * 10 + sum[i]; // 余数左移一位再落下当前位
        quotient[i] = (int)(remainderVal / n);     // 商的当前位
        remainderVal %= n;
    }
    // 4. 输出商（去掉前导零）
    int pos = sumLen - 1;
    while (pos > 0 && quotient[pos] == 0) pos--; // 跳过前导零（至少保留一位）
    for (int i = pos; i >= 0; i--) printf("%d", quotient[i]);
    printf("\n");
    // 5. 输出余数
    printf("%lld\n", remainderVal);
    return 0;
}
