/*
 * 题目：同分即队友（S0518B2）
 * 思路：
 * 1. n 名选手有姓名和分数，按分数从高到低排名；
 * 2. 分数相同的选手必须保持报名（输入）时的先后顺序，即稳定排序；
 * 3. 用归并排序实现：归并时左半分数不小于右半分数时优先取左半，
 *    相等时先取的正好是输入中靠前的选手，稳定性得到保证；
 * 4. 用结构体存姓名和分数，排好后逐行输出姓名。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

// 选手结构体：姓名 + 分数
struct Player {
    string name;
    long long s;
};

Player p[MAXN]; // p[i]：第 i 个输入的选手（下标从 0 开始）
Player tmp[MAXN]; // 归并用临时数组

// 稳定归并排序：按分数从高到低，同分保持原顺序
void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(l, mid);               // 排左半
    mergeSort(mid + 1, r);           // 排右半
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        // 注意用 >=：左半分数不低于右半时优先取左半，保证同分时输入顺序不变
        if (p[i].s >= p[j].s) tmp[k++] = p[i++];
        else tmp[k++] = p[j++];
    }
    while (i <= mid) tmp[k++] = p[i++];
    while (j <= r)   tmp[k++] = p[j++];
    for (int q = l; q <= r; q++) p[q] = tmp[q];
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> p[i].name >> p[i].s;
    mergeSort(0, n - 1);
    for (int i = 0; i < n; i++) cout << p[i].name << "\n";
    return 0;
}
