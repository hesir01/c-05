// 思路：
// 1. 读入 n 个数，把它们全部乘起来（这里不需要真的乘，而是分解质因数）。
// 2. 对每个数做质因数分解，把得到的"质数->指数"累加到一张表里。
//    - 用两个普通数组分别存质因子 prime[] 和对应指数 exp[]，
//      不借助 map 等高级容器。
// 3. 根据唯一分解定理：乘积 = p1^e1 * p2^e2 * ...
//    约数个数 = (e1+1) * (e2+1) * ... ，结果对 1e9+7 取模。
// 4. 数据范围：n<=100，每个数<=2e9，试除法分解足够快。

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long prime[400];   // 出现过的质因子
long long ex[400];      // 对应的累计指数
int cnt = 0;            // 不同质因子的个数

// 把质因子 p 的指数 e 累加到表中
void add(long long p, long long e) {
    for (int i = 0; i < cnt; i++) {
        if (prime[i] == p) {       // 已存在，指数相加
            ex[i] += e;
            return;
        }
    }
    prime[cnt] = p;                // 新质因子，追加
    ex[cnt] = e;
    cnt++;
}

int main() {
    int n;
    cin >> n;
    // 质因数分解 
    for (int k = 0; k < n; k++) {
        long long x;
        cin >> x;
        // 试除法分解 x 的质因数
        for (long long d = 2; d * d <= x; ) {
            if (x % d == 0) {
                long long e = 0; // 记录当前的次方
                while (x % d == 0) { x /= d; e++; }
                add(d, e);
            } else {
                d++;
            }
        }
        if (x > 1) add(x, 1);  // 剩下的部分也是质因子
    }

    // 约数个数 = 连乘 (exp[i]+1)
    long long ans = 1;
    for (int i = 0; i < cnt; i++) {
        ans = (ans * (ex[i] + 1)) % MOD;
    }

    cout << ans << endl;

    return 0;
}
