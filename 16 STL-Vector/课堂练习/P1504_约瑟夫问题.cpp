// 思路：约瑟夫递推 f(1)=0, f(i)=(f(i-1)+M)%i，最后编号为 f(N)+1（1-based）
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    long long N, M; cin >> N >> M;
    long long f = 0;
    for (long long i = 2; i <= N; ++i) f = (f + M) % i;
    cout << f + 1 << '\n';
    return 0;
}
