#include <bits/stdc++.h>
using namespace std;
int n;
int a[1005];
int fun(int left, int right) {
    // 边界：
    if (left == right) {
        return a[left];
    }
    // 求一个中间值
    int mid = (left + right) / 2;
    // 左半边的最大值
    int leftmax = fun(left, mid);
    // 右半边的最大值
    int rightmax = fun(mid + 1, right);

    return max(leftmax, rightmax);
}
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    cout << fun(1, n);

    return 0;
}
