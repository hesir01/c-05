#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、要踩奶牛叠罗汉到书架高度 B，且用最少的奶牛 -> 选最高的奶牛。
2、把所有奶牛高度从大到小排序，依次累加，直到总和 >= B。
3、统计用到的奶牛数量即为答案。
*/
long long n, B, i, h[20005], sum, ans;

int main() {
    cin >> n >> B;
    for (i = 0; i < n; i++) cin >> h[i];
    sort(h, h + n, greater<long long>());   // 从高到矮
    for (i = 0; i < n; i++) {
        sum += h[i];
        ans++;
        if (sum >= B) break;
    }
    cout << ans << endl;
    return 0;
}
