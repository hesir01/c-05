/*
 * 题目：合并有序序列（S0517C5）
 * 思路：
 * 1. 归并排序的核心一步：合并两个已排好序的数组。
 * 2. 双指针：i 指向第一个数组、j 指向第二个数组，
 *    每次比较 a[i] 与 b[j]，取较小者放入结果并后移对应指针；
 *    相等时任取一边（本题取 a 侧），相同元素全部保留。
 * 3. 一侧取完后，把另一侧剩余元素依次接上。
 * 4. 总共 O(n+m) 完成，不许对拼接后的数组重新排序。
 */
#include <bits/stdc++.h>
using namespace std;

long long a[100005], b[100005];  // 两个升序数组
long long c[200005];             // 合并结果

int main() {
    int n, m;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    for (int j = 1; j <= m; j++) cin >> b[j];

    // 双指针归并
    int i = 1, j = 1, k = 0;
    while (i <= n && j <= m) {
        if (a[i] <= b[j]) c[++k] = a[i++];  // 取较小者（相等取 a 侧）
        else c[++k] = b[j++];
    }
    while (i <= n) c[++k] = a[i++];  // a 的剩余部分
    while (j <= m) c[++k] = b[j++];  // b 的剩余部分

    // 输出合并结果
    for (int t = 1; t <= k; t++) {
        cout << c[t];
        if (t < k) cout << ' ';
    }
    cout << endl;
    return 0;
}
