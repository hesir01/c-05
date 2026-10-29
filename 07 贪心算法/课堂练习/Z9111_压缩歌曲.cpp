#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、硬盘大小 m，n 首歌每首有原大小 a 和压缩后 b（b<a）。要所有歌都装下，且压缩的歌尽量少。
2、先算所有歌原大小之和 sum。若 sum <= m，不用压缩，输出 0。
3、否则按“压缩能省下的空间”(a-b)从大到小排序，优先压缩最省的歌，每压缩一首 sum 减少 (a-b)。
4、压缩到 sum <= m 为止；若全部压缩后仍 > m，输出 -1。
*/
struct Song { long long a, b, save; } s[100005];
long long n, m, i, sum, ans;

bool cmp(Song x, Song y) { return x.save > y.save; }   // 省空间多的优先

int main() {
    cin >> n >> m;
    for (i = 0; i < n; i++) {
        cin >> s[i].a >> s[i].b;
        s[i].save = s[i].a - s[i].b;
        sum += s[i].a;
    }
    if (sum <= m) { cout << 0 << endl; return 0; }
    sort(s, s + n, cmp);
    for (i = 0; i < n; i++) {
        sum -= s[i].save;             // 压缩这首，总占用减少
        ans++;
        if (sum <= m) break;
    }
    if (sum <= m) cout << ans << endl;
    else cout << -1 << endl;
    return 0;
}
