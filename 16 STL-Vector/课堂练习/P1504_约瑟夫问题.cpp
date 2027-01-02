// 思路：约瑟夫递推 O(N) 求最后一个出列者的编号
// 1. n 个人编号 1..n 围成一圈，每次报数到 m 出列，求最后出列的人的编号。
// 2. 设 f(i) 为 i 个人时最后出列者的 0-based 序号，则 f(1) = 0，
//    每增加一个人，起点向后偏移 m，故递推式 f(i) = (f(i-1) + m) % i。
// 3. 题目要求编号从 1 开始，最终答案是 f(n) + 1。
// 4. n <= 100000、m <= 10^9，用 long long 存 m 防溢出；递推只需 O(n) 时间，不需要模拟删除。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll N, M;
    cin >> N >> M;
    ll f = 0;                         // f(1) = 0（0-based）
    for (ll i = 2; i <= N; ++i) {
        f = (f + M) % i;              // 约瑟夫递推
    }
    cout << f + 1 << "\n";            // 转回 1-based 编号
    return 0;
}
