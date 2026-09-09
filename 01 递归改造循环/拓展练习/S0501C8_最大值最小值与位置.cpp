#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、读入 n 与数组，以第一个元素初始化最大值 mx、最小值 mn、最大值位置 pos=1；
2、从第二个元素开始一次遍历：用「严格大于」更新 mx 并记录首次出现位置 pos，
   用「严格小于」更新 mn；
3、遍历结束输出 mx、mn、pos（最大值首次出现下标，从 1 开始）。
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    long long x, mx, mn;
    int pos = 1;
    for (int i = 1; i <= n; ++i) {
        cin >> x;
        if (i == 1) {
            mx = mn = x; // 以第一个元素初始化
        } else {
            if (x > mx) {
                mx = x;
                pos = i;
            } // 严格大于，保证记录首次出现
            if (x < mn)
                mn = x;
        }
    }
    cout << mx << " " << mn << " " << pos << endl;
    return 0;
}
