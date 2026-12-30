#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、同一时间礼堂只能一个活动，要安排尽量多的活动 -> 经典活动选择（贪心）。
2、按结束时间从小到大排序，优先选结束早的，能给后面留出更多时间。
3、依次扫描：若当前活动开始时间 >=
上一个被选活动的结束时间，就选它（结束=开始不算冲突）。 4、计数即为最多活动数。
*/
struct Act {
    long long b, e;
} a[1005];
long long n, i, ans, last;

bool cmp(Act x, Act y) { return x.e < y.e; } // 按结束时间升序

int main() {
    cin >> n;
    for (i = 0; i < n; i++)
        cin >> a[i].b >> a[i].e;
    sort(a, a + n, cmp);
    last = -1; // 结束时间
    for (i = 0; i < n; i++) {
        if (a[i].b >= last) { // 不与上一个冲突
            ans++;
            last = a[i].e;
        }
    }
    cout << ans << endl;
    return 0;
}
