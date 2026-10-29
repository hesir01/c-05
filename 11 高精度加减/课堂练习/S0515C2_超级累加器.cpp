#include <bits/stdc++.h>
using namespace std;

/*
思路：
1. 用 int 数组 sum 逆序保存当前的累加和，初始全为 0。
2. 逐个读入 n 个大整数：
   - 把当前数逆序存入临时数组 t（低位在下标 0）；
   - 将 t 加到 sum 上：从低位到高位逐位相加，本位 %10，进位 /10。
3. n 次累加后，sum 即为所有数的和。
4. 反向输出 sum，并去掉前导零。
*/

const int MAXD = 205; // 最多 1000 个 100 位数相加，结果不超过 200 位
int sum[MAXD];        // 累加和（逆序）
int t[MAXD];          // 临时数组

int main() {
    int n;
    cin >> n;
    for (int k = 0; k < n; k++) {
        string s;
        cin >> s;
        int len = s.length();
        // 清空临时数组
        for (int i = 0; i < MAXD; i++) t[i] = 0;
        // 逆序存入 t
        for (int i = 0; i < len; i++) t[i] = s[len - 1 - i] - '0';
        // 加到 sum 上
        int carry = 0;
        for (int i = 0; i < MAXD; i++) {
            sum[i] = sum[i] + t[i] + carry;
            carry = sum[i] / 10;
            sum[i] = sum[i] % 10;
        }
    }
    // 去掉前导零后输出
    int pos = MAXD - 1;
    while (pos > 0 && sum[pos] == 0) pos--;
    for (int i = pos; i >= 0; i--) cout << sum[i];
    cout << endl;
    return 0;
}
