#include <bits/stdc++.h>
using namespace std;
int a[1005], n;
bool fun(int l, int r) {
    // 边界
    if (l == r)
        return true;

    int mid = (l + r) / 2;
    // 左边边有序
    bool f_l = fun(l, mid);
    // 右半边有序
    bool f_r = fun(mid + 1, r);
    // 连接处是否有序
    bool ljc = a[mid] <= a[mid + 1];

    return f_l && f_r && ljc;
}
int main() {

    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    if (fun(1, n)) {
        cout << "YES";

    } else {
        cout << "NO" << endl;
    }

    return 0;
}
