#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、读入 n，用计数器 cnt 记录"把数位和替换原数"的处理次数；
2、只要 n >= 10，就进入循环：求 n 的各位数字之和替换 n，cnt 加一；
3、循环结束（n 已是一位数）时，n 即数字根，输出 cnt 与 n。
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long n;
    cin >> n;
    int cnt = 0;
    while (n >= 10) {
        long long s = 0, t = n;
        while (t > 0) {
            s += t % 10;   // 累加当前最低位
            t /= 10;        // 去掉最低位
        }
        n = s;             // 用数位和替换原数
        cnt++;
    }
    cout << cnt << " " << n << endl;
    return 0;
}
