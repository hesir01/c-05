#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
int a[N], b[N], tmp[2 * N];
// l:第一个数组的起始下标， mid，第一个数组的结束下标， r,第二个数组的结束下标；

void merge(int n, int m) {

    int i = 1, j = 1, k = 1; // k: 是tmp数组放了几个值
    while (i <= n && j <= m) {

        if (a[i] <= b[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = b[j++];
        }
    }
    // 考虑a数组是否还剩下一些数据呢？
    while (i <= n)
        tmp[k++] = a[i++];
    // 考虑b数组是否还剩下一些数据呢？
    while (j <= m)
        tmp[k++] = b[j++];
    // 拷贝回去，归并排序一定要拷贝
}
int n, m;
int main() {

    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    cin >> m;
    for (int i = 1; i <= m; i++)
        cin >> b[i];

    merge(n, m);

    for (int i = 1; i <= n + m; i++) {
        cout << tmp[i] << " ";
    }

    return 0;
}
