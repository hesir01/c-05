/* 题目：小杨找第k小因子（S0519P5）
 * 思路：
 * 1. n 最大 1e9，不能从 1 枚举到 n 找因子，但因子总是「成对出现」的：
 *    若 d 能整除 n，则 n/d 也是 n 的因子，且两者一个 <= sqrt(n)、一个 >= sqrt(n)。
 * 2. 所以只需枚举 d = 1 ~ sqrt(n)（最多约 31623 次）：
 *    若 n % d == 0，就把 d 和 n/d 都收集起来；
 *    当 d == n/d（n 是完全平方数）时只收一次，避免重复。
 * 3. 收集完成后把因子数组升序排序（这里手写插入排序，元素个数最多只有一千多个，
 *    因为 1e9 以内约数的个数不超过 1344 个，插入排序完全够用）。
 * 4. 排序后答案就在第 k 个位置：若因子总数少于 k，说明不存在，输出 -1。
 * 5. n 最大 1e9，用 long long 存放，避免中间计算溢出（如 d*d 比较时）。
 */

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXF = 5000;      // 因子个数上限（1e9 内最多约 1344 个）

ll n;                       // 待分解的数
int k;                      // 求第 k 小
ll fac[MAXF];               // 收集到的因子
int cnt = 0;                // 因子个数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> k;

    // 第一步：成对枚举因子，只枚举到 sqrt(n)
    for (ll d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            fac[cnt] = d;       // 较小的因子
            cnt++;
            if (d != n / d) {   // 较大的因子，与 d 相同则只收一次
                fac[cnt] = n / d;
                cnt++;
            }
        }
    }

    // 第二步：插入排序，把因子排成升序
    for (int i = 1; i < cnt; ++i) {
        ll key = fac[i];
        int j = i - 1;
        while (j >= 0 && fac[j] > key) {
            fac[j + 1] = fac[j];
            j--;
        }
        fac[j + 1] = key;
    }

    // 第三步：有序数组上直接定位第 k 小
    if (k > cnt) {
        cout << -1 << "\n";
    } else {
        cout << fac[k - 1] << "\n";
    }
    return 0;
}
