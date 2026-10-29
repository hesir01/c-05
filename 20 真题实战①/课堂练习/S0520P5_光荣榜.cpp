/* 题目：光荣榜（S0520P5）
 * 思路：
 * 1. 用结构体记录每位同学的姓名、总分、输入编号；
 * 2. 手写归并排序（n 可达 10^5，冒泡排序会超时）：总分大的在前，总分相同则编号小的在前；
 * 3. 输出排序后前 m 名的姓名。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

struct Student {      // 学生结构体
    char name[25];    // 姓名不含空格
    long long score;  // 总分，最大 10^9
    int id;           // 输入编号 1 ~ n
};

int n, m;
Student stu[MAXN];    // 学生数组
Student tmpArr[MAXN]; // 归并排序的辅助数组

// 比较函数：a 应排在 b 前面返回 true
bool better(Student x, Student y) {
    if (x.score != y.score) return x.score > y.score;  // 分高在前
    return x.id < y.id;                                // 同分编号小在前
}

// 归并排序：对 stu[l..r] 排序
void mergeSort(int l, int r) {
    if (l >= r) return;                    // 只剩一个元素，有序
    int mid = (l + r) / 2;
    mergeSort(l, mid);                     // 排序左半部分
    mergeSort(mid + 1, r);                 // 排序右半部分
    int i = l, j = mid + 1, k = l;         // 归并两个有序段
    while (i <= mid && j <= r) {
        if (better(stu[i], stu[j])) tmpArr[k++] = stu[i++];
        else                        tmpArr[k++] = stu[j++];
    }
    while (i <= mid) tmpArr[k++] = stu[i++];
    while (j <= r)   tmpArr[k++] = stu[j++];
    for (int t = l; t <= r; t++) stu[t] = tmpArr[t];  // 写回
}

int main() {
    ios::sync_with_stdio(false);  // n 较大，加快读入
    cin.tie(0);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> stu[i].name >> stu[i].score;
        stu[i].id = i;
    }
    mergeSort(1, n);
    for (int i = 1; i <= m; i++)  // 输出前 m 名姓名
        cout << stu[i].name << '\n';
    return 0;
}
