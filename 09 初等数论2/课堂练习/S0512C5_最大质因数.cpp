/*
 * 题目：最大质因数（S0512C5）
 * 思路：
 * 1. 预处理 1~1e6 每个数的最大质因数 maxPF[i]（largest prime factor）。
 * 2. 筛法过程：遍历 i=2..上限，若 i 是质数（maxPF[i]==0），则 maxPF[i]=i，
 *    并把 i 作为它所有倍数（尚未确定最大质因数的）的候选最大质因数。
 *    （用类似埃氏筛：for j=i; j<=上限; j+=i 若 maxPF[j]==0 则 maxPF[j]=i）
 *    这样每个数最后被记录到的最大质因数，就是遍历到的最大质数因子。
 * 3. 对每个询问 ai，直接输出 maxPF[ai]（质数本身的最大质因数就是它自己）。
 * 4. 用 long long 处理筛法中乘法，避免溢出。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXA = 1000000 + 5;    // ai 最大为 10^6
int maxPF[MAXA];                 // maxPF[i]：i 的最大质因数，0 表示尚未确定

int main() {
    int n;
    cin >> n;

    // 预处理每个数的最大质因数（上限取 10^6）
    int limit = 1000000;
    for (int i = 2; i <= limit; i++) {
        if (maxPF[i] == 0) {     // i 是质数
            maxPF[i] = i;
            for (long long j = (long long)i; j <= limit; j += i) {
                maxPF[(int)j] = i;   // 无条件覆盖：i 从小到大递增，最后写入的就是最大质因数
            }
        }
    }

    // 逐个输出每个数的最大质因数，空格分隔
    bool first = true;
    while (n--) {
        int x;
        cin >> x;
        if (!first) cout << " ";
        cout << maxPF[x];
        first = false;
    }
    cout << endl;

    return 0;
}
