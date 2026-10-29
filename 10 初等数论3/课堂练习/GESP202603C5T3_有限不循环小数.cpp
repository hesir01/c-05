#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 分数 1/a 能化为有限小数，当且仅当约分后分母的质因数只含 2 和 5。
//    由于 1/a 已是最简分数（分子为 1，与 a 互质），所以 a 的质因子只能有 2 和 5。
//    即 a 形如 2^x * 5^y（x, y 为非负整数），这样的 a 称为"终止数"。
// 2. 预处理出所有 <= 10^6 的终止数（枚举 2^x * 5^y 的所有组合），存入有序数组。
// 3. 对每个询问 [L, R]，用二分查找统计数组中有多少个落在 [L, R] 区间内。

const int LIMIT = 1000000;
vector<long long> term; // 所有终止数

int main() {
    // 生成所有 <= LIMIT 的终止数
    for (long long p2 = 1; p2 <= LIMIT; p2 *= 2) {
        for (long long p5 = 1; p2 * p5 <= LIMIT; p5 *= 5) {
            term.push_back(p2 * p5);
        }
    }
    sort(term.begin(), term.end());

    long long L, R;
    cin >> L >> R;
    // lower_bound：第一个 >= L 的位置；upper_bound：第一个 > R 的位置
    auto l = lower_bound(term.begin(), term.end(), L);
    auto r = upper_bound(term.begin(), term.end(), R);
    cout << (r - l) << endl;
    return 0;
}
