/*
 * 题目：合并果子（S0521C3）
 * 思路：
 * 1. 每次合并任意两堆，代价为新堆果子数，求最小总代价。
 * 2. 贪心：每次选最小的两堆合并（哈夫曼思想）。
 * 3. n <= 5000，不用优先队列也能高效实现「排序 + 双队列」：
 *    - 先把初始堆排序；
 *    - 队列 q1 存原始堆（已升序），队列 q2 存合并产生的新堆（合并和是递增的，天然有序）；
 *    - 每次从 q1、q2 的队首中取全局最小的两堆合并，新堆尾插进 q2。
 * 4. 总代价最大约 5000 * 5e12 量级，必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

long long a[5005];      // 初始果子堆
long long q1[5005];     // 队列1：原始堆（升序）
long long q2[5005];     // 队列2：合并产生的新堆（生成顺序即升序）
int h1 = 0, t1 = 0;     // q1 队首/队尾
int h2 = 0, t2 = 0;     // q2 队首/队尾

// 取两队列队首中较小的那个（并弹出）
long long popMin() {
    bool use1;
    if (h1 < t1 && h2 < t2) use1 = (q1[h1] <= q2[h2]);  // 两队都非空，比队首
    else use1 = (h1 < t1);                              // 只有一队非空
    return use1 ? q1[h1++] : q2[h2++];
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    // 手写选择排序（n<=5000，O(n^2) 约 2500 万次，可接受）
    for (int i = 0; i < n; i++) {
        int mi = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[mi]) mi = j;
        }
        long long tmp = a[i]; a[i] = a[mi]; a[mi] = tmp;
    }
    for (int i = 0; i < n; i++) q1[t1++] = a[i];  // 装入队列1

    long long total = 0;  // 总代价
    // 共合并 n-1 次
    for (int step = 1; step < n; step++) {
        long long x = popMin();
        long long y = popMin();
        long long s = x + y;
        total += s;
        q2[t2++] = s;      // 新堆进入队列2（和递增，保持有序）
    }

    cout << total << endl;
    return 0;
}
