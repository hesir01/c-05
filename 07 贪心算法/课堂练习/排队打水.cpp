#include <bits/stdc++.h>
using namespace std;
long long  n, a[100005], ans = 0;
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    // 排序
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; i++) {
        // 当前位置后面的人有几个，n - i ，每个人等待的时间就是我接水的时间
        ans += (n - i) * a[i];
    }
    cout << ans;
    return 0;
}
