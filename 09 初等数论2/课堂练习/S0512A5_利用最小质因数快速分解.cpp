/*
 * 题目：利用最小质因数快速分解（S0512A5）
 * 思路：
 * 1. 先用筛法预处理出 1~n 中每个数的最小质因数 minPF[i]（smallest prime factor）。
 * 2. 筛法过程：遍历 i=2..n，若 minPF[i]==0 说明 i 是质数，令 minPF[i]=i，
 *    并把 i 作为它所有倍数（尚未确定最小质因子的）的最小质因数。
 *    （用类似埃氏筛的方式：for j=i; j<=n; j+=i 若 minPF[j]==0 则 minPF[j]=i）
 * 3. 对每个询问 x，不断用 x % minPF[x] 链式分解：
 *    输出 minPF[x]，然后 x = x / minPF[x]，直到 x 变为 1。
 * 4. 这样每次分解只与 x 的不同质因子个数有关，速度很快，可支持 q=10^5 次询问。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000 + 5;    // n 最大为 10^6
int minPF[MAXN];                 // minPF[i]：i 的最小质因数，0 表示尚未确定

int main() {
    int n, q;
    cin >> n >> q;

    // 预处理每个数的最小质因数
    for (int i = 2; i <= n; i++) {
        if (minPF[i] == 0) {     // i 是质数
            minPF[i] = i;
            // i 的所有倍数中，尚未确定最小质因数的，最小质因数就是 i
            for (long long j = (long long)i; j <= n; j += i) {
                if (minPF[(int)j] == 0) minPF[(int)j] = i;
            }
        }
    }

    // 处理 q 次询问
    while (q--) {
        int x;
        cin >> x;
        bool first = true;
        while (x > 1) {
            int p = minPF[x];
            if (!first) cout << " ";
            cout << p;
            first = false;
            x /= p;
        }
        cout << endl;
    }

    return 0;
}
