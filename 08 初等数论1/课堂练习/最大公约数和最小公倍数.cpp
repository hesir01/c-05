#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll a, b;
ll gcd(ll a, ll b) {
    // 当b为0的时候，a就是最小公约数
    while (b) {
        ll y = a % b;
        a = b;
        b = y;
    }

    return a;
}

int main() {

    cin >> a >> b;

    ll d = gcd(a, b);
    ll c = a / d * b;

    cout << d << endl;
    cout << c << endl;

    return 0;
}
