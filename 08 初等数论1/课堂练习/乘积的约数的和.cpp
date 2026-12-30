#include <bits/stdc++.h>
using namespace std;
/*

思路：2 * 12 的质因子个数其实等于 2*2*2*3 = 2^3+3^1


(2^0 +2 ^1 +2^2 + 2^3 ) * (3^0 + 3^1)


一句话：


*/
const long long MOD = 1e9 + 7;
typedef long long ll;
ll p[500];
ll e[500];
int n;
ll x; // 临时存
// 记录当前数组的个数
int k = 0;
void add(ll pp, ll c) {

    for (ll i = 1; i <= k; i++) {
        // 如果找到了对应的质因子
        if (p[i] == pp) {
            e[i] += c; // 记录一下次数
            return;    // 结束
        }
    }
    // 如果没有的话， 在新的位置
    k++;
    p[k] = pp;
    e[k] = c;
}

int main() {
    cin >> n;
    while (n--) {
        cin >> x;

        // 质因数分解
        for (ll i = 2; i <= sqrt(x); i++) {
            if (x % i == 0) {
                int c = 0; // 记录有几个i可以整除x
                while (x % i == 0) {
                    x = x / i;
                    c++;
                }
                // 计算出来的记过记录一下
                add(i, c);
            }
        }
        // 如果有一个大于1，说明x最后也是一个质因子
        if (x > 1)
            add(x, 1);
    }
    // 遍历每一个底数
    ll ans = 1;
    for (ll i = 1; i <= k; i++) {

        ll ds = p[i] % MOD; // 第i个底数
        ll t = 1; // 权重
        ll sum = 1;
        for (ll j = 1; j <= e[i]; j++) {
            t = t * ds % MOD;
            sum = (sum + t) % MOD;
        }
        ans = ans * sum % MOD;
    }
    cout << ans << endl;

    return 0;
}
