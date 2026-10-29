/* 题目：哥德巴赫拆分（S0520B3）
 * 思路：
 * 1. 用埃氏筛法把 2 ~ n 范围内的质数标记出来；
 * 2. 从最小的质数 p = 2 开始枚举，检查 p 和 n - p 是否都是质数；
 * 3. 找到第一组满足条件的 (p, n-p) 即为 p 最小的拆分，输出后结束。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int n;
bool isComposite[MAXN];  // true 表示合数

void sieve() {           // 埃氏筛：标记所有合数
    isComposite[0] = isComposite[1] = true;
    for (int i = 2; i * i < MAXN; i++)
        if (!isComposite[i])
            for (int j = i * i; j < MAXN; j += i)
                isComposite[j] = true;
}

int main() {
    cin >> n;
    sieve();
    for (int p = 2; p <= n / 2; p++) {  // p <= q，所以 p 只需枚举到 n/2
        if (!isComposite[p] && !isComposite[n - p]) {
            cout << p << ' ' << n - p << endl;
            return 0;  // 从小到大枚举，第一组就是 p 最小的
        }
    }
    return 0;
}
