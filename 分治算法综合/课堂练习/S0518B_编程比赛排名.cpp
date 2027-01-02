/*
 * 题目：编程比赛排名（稳定排序）（S0518B）
 * 思路：
 * 1. 每位选手有编号（报名顺序）和分数，要求按分数从小到大排，
 *    分数相同保持报名顺序（稳定排序）；
 * 2. 冒泡/插入排序是稳定的但 O(n^2) 会超时，std::sort 快但不稳定，
 *    所以采用归并排序：既稳定（相等时先取左半的元素）又是 O(n log n)；
 * 3. 归并时比较分数，左半分数不大于右半分数时优先取左半，
 *    这样分数相同的选手一定保持原来的先后顺序；
 * 4. 排好后依次输出选手编号。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int score[MAXN]; // score[i]：编号 i 的选手的分数（下标从 1 开始）
int id[MAXN];    // id[i]：排在第 i 位的选手编号（参与排序的数组）
int tmp[MAXN];   // 归并用临时数组

// 稳定归并排序：按分数从小到大，同分保持原顺序
void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(l, mid);               // 排左半
    mergeSort(mid + 1, r);           // 排右半
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        // 注意用 <=：左半分数不大于右半时优先取左半，保证稳定性
        if (score[id[i]] <= score[id[j]]) tmp[k++] = id[i++];
        else tmp[k++] = id[j++];
    }
    while (i <= mid)   tmp[k++] = id[i++];
    while (j <= r)     tmp[k++] = id[j++];
    for (int p = l; p <= r; p++) id[p] = tmp[p];
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> score[i];
        id[i] = i;                   // 初始顺序就是报名顺序
    }
    mergeSort(1, n);
    for (int i = 1; i <= n; i++) {
        cout << id[i];
        if (i < n) cout << ' ';      // 数字之间用空格隔开
    }
    cout << endl;
    return 0;
}
