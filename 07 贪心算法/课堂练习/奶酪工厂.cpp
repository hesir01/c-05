#include <bits/stdc++.h>
using namespace std;
long long n, s, c, y ,ans;
int main() {
    cin >> n >> s; // s:每多一周，库存的价格增加s
    long long b = 1e18; // 之前的生产的价格

    for (long long i = 1; i <= n; i++) {
        // 输入当前周的c：生成一个奶酪的成本 ， y：当前周需要的数量
        cin >> c >> y;
        // 如果之前的生产价格更低，就用之前的价格生成
        if (c < b)
            b = c;
        ans += b * y; // 需要花的钱
        // 下个月的成本
        b += s; // 每个月累计
    }

    cout << ans << endl;

    return 0;
}
