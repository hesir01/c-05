#include <bits/stdc++.h>
using namespace std;
// 1、 数据有序，（不要求升 或者降序） 今天用升序
// 2、 一般解决数据量比较多的时候

int a[10] = {0, 1, 3, 3, 4, 4, 4, 9, 10};
int n = 8;

int l, r, mid;
int x = 4;

int erfenz(int l, int r, int x) {
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (a[mid] == x)
            r = mid - 1;
        else if (a[mid] > x)
            r = mid - 1;
        else
            l = mid + 1;
    }
    return l;
}
// 在l 到 r 这个 区间找 x
// int fun(int l, int r) {

//     // 边界
//     if (l > r)
//         return -1;
//     mid = l + (r - l) / 2;
//     if (a[mid] == x)
//         return mid;
//     if (a[mid] > x)
//         return fun(l, mid - 1);
//     return fun(mid + 1, r);
// }
// 左边界的本质：就是找第一个 >= x 的位置
int fun1(int l, int r) {
    while (l <= r) {
        // mid = (l + r ) / 2;
        // mid = (l+ r) >> 1;
        mid = l + (r - l) / 2; // 防止数据溢出
        // 如果 a[mid] == x
        if (a[mid] == x) {
            r = mid -
                1; // 找到了x不代表是第一个把，所以继续往左边找， r = mid - 1
            // 如果 a[mid] > x
        } else if (a[mid] > x) {
            r = mid - 1;
            // 说明答案在右边
        } else {
            l = mid + 1;
        }
    }
    return l; // l：是最有可能的位置，但是不确定？ 一定要判断
}
// 本质： 找右边界的本质：其实是找 （第一个 > x 的位置） - 1
int fun2(int l, int r) {
    while (l <= r) {
        // mid = (l + r ) / 2;
        // mid = (l+ r) >> 1;
        mid = l + (r - l) / 2; // 防止数据溢出
        // 如果 a[mid] == x
        if (a[mid] == x) {
            l = mid + 1; // 找到了x不代表是第一个把，所以继续往左边找， r = mid - 1
            // 如果 a[mid] > x
        } else if (a[mid] > x) {
            r = mid - 1;
            // 说明答案在右边
        } else {
            l = mid + 1;
        }
    }
    return r; // r：是最有可能的位置，但是不确定？ 一定要判断
}

int main() {
    // 闭区间写法
    l = 1, r = n;
    // int p = fun1(l, r);
    // if (a[p] == x) {
    //     cout << p << endl;
    // } else {
    //     cout << -1 << endl;
    // }

    cout << erfenz(l, r, x) << endl;

    return 0;
}
