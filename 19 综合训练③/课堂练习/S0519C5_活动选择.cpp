/* 题目：活动选择（S0519C5）
 * 思路：
 * 1. 要在若干时间段里选出尽量多的互不冲突活动（结束时刻等于开始时刻不算冲突）。
 * 2. 最优策略（经典贪心）：每次都选「结束时间最早且不冲突」的活动。
 *    理由：结束越早，之后剩下的时间越多，能塞下的活动就越多，
 *    而先选的活动并没有比别的选择更"占便宜"，所以贪心不会吃亏。
 * 3. 因此第一步要把所有活动按结束时刻从小到大排序。
 *    这里手写归并排序（分治）：把区间一分为二各自排好，再合并两个有序段。
 *    时间复杂度 O(n log n)，n = 1e5 也能轻松跑完（冒泡/插入的 O(n^2) 会超时）。
 * 4. 第二步顺序扫描：用 last 记录上一个已选活动的结束时刻（初始为 -1）。
 *    若当前活动开始时刻 s[i] >= last，就选它，答案加 1 并更新 last = t[i]。
 * 5. 起止时刻最大 1e9，int 装得下，但为统一与稳妥仍用 long long。
 */

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;

int n;                      // 活动个数
ll s[MAXN], t[MAXN];        // 各活动开始、结束时刻
ll tmpS[MAXN], tmpT[MAXN];  // 归并排序的临时数组

// 归并排序：对下标区间 [l, r] 按结束时刻 t 升序排序
void mergeSort(int l, int r) {
    if (l >= r) return;                 // 只剩一个元素，天然有序
    int mid = (l + r) / 2;
    mergeSort(l, mid);                  // 排左半段
    mergeSort(mid + 1, r);              // 排右半段

    int i = l, j = mid + 1, k = l;      // 双指针合并两个有序段
    while (i <= mid && j <= r) {
        if (t[i] <= t[j]) {             // 取结束时刻更小的那一个
            tmpS[k] = s[i];
            tmpT[k] = t[i];
            i++;
        } else {
            tmpS[k] = s[j];
            tmpT[k] = t[j];
            j++;
        }
        k++;
    }
    while (i <= mid) {                  // 左段剩余
        tmpS[k] = s[i];
        tmpT[k] = t[i];
        i++;
        k++;
    }
    while (j <= r) {                    // 右段剩余
        tmpS[k] = s[j];
        tmpT[k] = t[j];
        j++;
        k++;
    }
    for (int p = l; p <= r; ++p) {      // 拷回原数组
        s[p] = tmpS[p];
        t[p] = tmpT[p];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> s[i] >> t[i];
    }

    // 第一步：按结束时刻升序排序
    mergeSort(0, n - 1);

    // 第二步：贪心扫描，能接上就选
    int ans = 0;
    ll last = -1;                       // 上一个已选活动的结束时刻
    for (int i = 0; i < n; ++i) {
        if (s[i] >= last) {             // 开始时刻不早于上次结束，不冲突
            ans++;
            last = t[i];
        }
    }

    cout << ans << "\n";
    return 0;
}
