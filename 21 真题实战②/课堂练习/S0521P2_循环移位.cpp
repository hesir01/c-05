/*
 * 题目：循环移位（S0521P2）
 * 思路：
 * 1. 序列向右循环移位 k 次：每次最后一个元素移到最前面。
 * 2. k 可能很大（<= 1e9），但移 n 次就回到原样，所以先 k = k % n。
 * 3. 右移 k 位后，新序列的第 i 个（0 基）就是原序列的第 (i - k + n) % n 个。
 * 4. n 可达 2e5，直接按下标映射输出即可，O(n) 完成。
 */
#include <bits/stdc++.h>
using namespace std;

long long a[200005];  // 原序列

int main() {
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 0; i < n; i++) cin >> a[i];

    k %= n;  // 移 n 次等于没移
    for (int i = 0; i < n; i++) {
        cout << a[(i - k % n + n) % n];  // 新位置 i 对应原下标
        if (i < n - 1) cout << ' ';
    }
    cout << endl;
    return 0;
}
