#include <bits/stdc++.h>
using namespace std;
// 函数的作用： 求两个数的最大公约/因数
long long  fun(long long m, long long n) {
    // 边界 
    if (m % n == 0)
        return n;
    // 其实就是求 n 和 m % n 的最大公因数
    return fun(n, m % n);
}
int main() {
    long long  m, n;
    cin >> m >> n;
    cout << fun(m, n);
    return 0;
}
