#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 读入正整数 N（约定 2 <= N <= 10^12），需要用 long long 防止溢出。
// 2. 用试除法分解质因数：从 i = 2 开始，只要 N 能被 i 整除，
//    就不断除以 i 并统计该质因子 i 出现的次数 cnt，记录下来。
// 3. 试除到 i * i > N 即可停止；若最后 N > 1，则它本身是一个大于 sqrt(原N) 的质因子。
// 4. 按质因数由小到大拼接结果字符串：
//    - 若某质因子只出现 1 次，输出 "p"；
//    - 若出现多次，输出 "p^cnt"（上箭头表示，左右不空格）。
//    - 不同质因子之间用 " * "（星号左右各一个空格）连接。
// 5. 注意只有单个质因子时直接输出该数本身（如 23）。

int main() {
    long long N;
    cin >> N;
    vector<pair<long long, int>> fac; // 每个元素为 (质因子, 次数)
    for (long long i = 2; i * i <= N; i++) {
        if (N % i == 0) {
            int cnt = 0;
            while (N % i == 0) {
                N /= i;
                cnt++;
            }
            fac.push_back({i, cnt});
        }
    }
    if (N > 1) { // 剩余的 N 是一个大质因子，次数为 1
        fac.push_back({N, 1});
    }
    string ans;
    for (int k = 0; k < (int)fac.size(); k++) {
        if (k > 0) ans += " * ";
        ans += to_string(fac[k].first);
        if (fac[k].second > 1) {
            ans += "^" + to_string(fac[k].second);
        }
    }
    cout << ans << endl;
    return 0;
}
