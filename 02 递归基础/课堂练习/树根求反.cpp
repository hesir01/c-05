#include <bits/stdc++.h>
using namespace std;
int n, s = 0;

void fun(int n) {
    if (n == 0)
        return;
    s = s * 10 + n % 10;
    fun(n / 10);
}

int main() {
    cin >> n;

    fun(n);
    cout << s << endl;
    return 0;
}
