#include <bits/stdc++.h>
using namespace std;
/*
思路（循环版，while(l<=r) 闭区间）：
1、排名 = 得分严格高于自己的同学数 + 1（相同得分排名相同）；
2、把得分升序排序，对每个得分 x 求第一个 > x 的位置 p：
   维护闭区间 [l, r]，mid=(l+r)/2；
   - a[mid] > x：答案在左（不含 mid），r = mid-1；
   - 否则 l = mid+1；
   - 退出时 l > r，l 即第一个 > x 的位置；
   严格大于 x 的人数 = n - p + 1，排名 = n - p + 2；
3、按原始顺序输出每个同学的排名。
注意：N 最大 100000，用 scanf/printf 提升读写效率。
*/
int n, x, a[100005], score[100005];

// 循环二分：在 a[l..r] 中求第一个 > x 的位置
int upper(int l, int r) {
    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] > x)
            r = mid - 1; // 答案在左半（不含 mid）
        else
            l = mid + 1; // 答案在右半
    }
    return l; // 退出时 l 即第一个 > x 的位置
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &score[i]);
        a[i] = score[i];
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i) {
        x = score[i];
        int p = upper(1, n);
        // cout << p - 1 << " " << endl;
        printf("%d\n", n - p + 2); // 这里要进行推导，不能直接得出，找规律找到就好了
    }
    return 0;
}
