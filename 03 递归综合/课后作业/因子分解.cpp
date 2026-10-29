#include <bits/stdc++.h>
using namespace std;
int a[101];
int n;
int main() {
    cin >> n;
    int m = n; // 注意 n在分解因子的时候被拆除了，所以要复制一份
    for (int i = 2; i * i <= n; i++) {
        while (m % i == 0) {
            a[i]++;
            // cout << i <<" ";
            m /= i;
        }
    }
    bool f = true;
    for (int i = 2; i * i <= n; i++) {
        if (a[i] != 0) {
            if (!f)
                cout << "*";
            f = false;
            cout << i;
            if (a[i] > 1)
                cout << "^" << a[i];
        }
    }
    if (m > 1) {
        if (!f)
            cout << "*";
        cout << m << endl;
    }

    return 0;
}
