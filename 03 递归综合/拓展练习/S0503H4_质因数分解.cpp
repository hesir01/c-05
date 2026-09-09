#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、读入 n，从 d=2 开始试除；
2、若 n 能被 d 整除，统计指数 e（while 除尽），按 "d^e" 写入结果（e==1 只写 d）；
3、d 不断加 1，直到 d*d > n；若最后 n>1，则 n 本身是最后一个质因子；
4、用 '*' 连接各质因子，输出分解式。
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long n;
    cin >> n;
    string ans;
    for (long long d = 2; d * d <= n; ++d) {
        if (n % d == 0) {
            int e = 0;
            while (n % d == 0) {
                n /= d;
                e++;
            }
            if (!ans.empty()) ans += "*";
            ans += to_string(d);
            if (e > 1) ans += "^" + to_string(e);
        }
    }
    if (n > 1) {
        if (!ans.empty()) ans += "*";
        ans += to_string(n);
    }
    cout << ans << endl;
    return 0;
}
