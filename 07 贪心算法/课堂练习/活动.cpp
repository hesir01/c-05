#include <bits/stdc++.h>
using namespace std;
int n, a[105], s = 0;

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    sort(a + 1, a + n + 1);

    for (int i = 1; i <= n; i += 2) {
        s += a[i + 1] - a[i]; // 计算一组的差值，求和
    }
    cout << s << endl;

    return 0;
}
