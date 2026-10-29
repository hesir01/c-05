#include <bits/stdc++.h>
using namespace std;
int n;
long long fun(int n) {
    if (n == 1)
        return 1;
    return n * fun(n - 1);
}
int main() {

    cin >> n;
    cout << fun(n);

    return 0;
}
