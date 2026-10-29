/*
 * 题目：作业调度（S0522C5）
 * 思路：
 * 1. 贪心策略：按截止时间 d 从早到晚依次做（交换论证：交换相邻两项不会使最大迟到变差）。
 * 2. 排序不用 STL，手写归并排序（结构体数组，按 d 升序，稳定）。
 * 3. 按排好的顺序模拟：用 long long 累计当前完成时刻 T（总耗时最大约 10^5*10^6=10^11，会超 int），
 *    每做完一项计算迟到量 T - d_i（若为正），取所有迟到量的最大值。
 * 4. 输出最大迟到时间的最小值（不迟到则输出 0）。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

struct Job {
    long long d; // 截止时间
    long long t; // 耗时
};

int n;             // 作业数
Job jobArr[MAXN];  // 作业数组
Job tmpArr[MAXN];  // 归并排序辅助数组

// 归并排序：按截止时间 d 升序
void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(l, mid);
    mergeSort(mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (jobArr[i].d <= jobArr[j].d) tmpArr[k++] = jobArr[i++];
        else tmpArr[k++] = jobArr[j++];
    }
    while (i <= mid) tmpArr[k++] = jobArr[i++];
    while (j <= r) tmpArr[k++] = jobArr[j++];
    for (int p = l; p <= r; p++) jobArr[p] = tmpArr[p];
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &jobArr[i].d, &jobArr[i].t);
    }
    // 1. 按截止时间从早到晚排序
    mergeSort(0, n - 1);
    // 2. 按顺序模拟，求最大迟到时间
    long long nowTime = 0;  // 当前完成时刻
    long long maxLate = 0;  // 最大迟到时间（初始 0，不迟到输出 0）
    for (int i = 0; i < n; i++) {
        nowTime += jobArr[i].t;               // 做完第 i 项作业
        if (nowTime > jobArr[i].d) {          // 超过截止时间才算迟到
            long long late = nowTime - jobArr[i].d;
            if (late > maxLate) maxLate = late;
        }
    }
    // 3. 输出最小可能的最大迟到时间
    printf("%lld\n", maxLate);
    return 0;
}
