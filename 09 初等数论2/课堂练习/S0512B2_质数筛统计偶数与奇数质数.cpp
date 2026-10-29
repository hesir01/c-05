/*
 * 题目：质数筛统计偶数与奇数质数（S0512B2）
 * 思路：
 * 1. 用埃氏筛预处理 2~n 的质数表。
 * 2. 唯一的偶数质数是 2，其余质数全部是奇数。
 * 3. 因此：偶数质数个数 = （若 n>=2 则为 1，否则为 0）；
 *         奇数质数个数 = 总质数个数 - 偶数质数个数。
 * 4. 直接遍历统计总质数个数，再减去偶数质数个数即可。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000 + 5;    // n 最大为 10^6
bool isPrime[MAXN];

int main() {
    int n;
    cin >> n;

    // 埃氏筛
    for (int i = 2; i <= n; i++) isPrime[i] = true;
    for (int i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (long long j = (long long)i * i; j <= n; j += i) {
                isPrime[(int)j] = false;
            }
        }
    }

    // 统计总质数个数
    int total = 0;
    for (int i = 2; i <= n; i++) if (isPrime[i]) total++;

    // 偶数质数只有 2；奇数质数 = 总数 - 偶数质数
    int even = (n >= 2) ? 1 : 0;
    int odd = total - even;
    cout << even << " " << odd << endl;

    return 0;
}
