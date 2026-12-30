#include <bits/stdc++.h>
using namespace std;
int a[100000];  // 2^100 , 大概就是30多位        100！ 3万位
int len = 1; // 存结果的长度
// 让a中的每一位 * x
void fun(int x) {

    int t = 0; // 存进位
    for (int i = 0; i < len; i++) {
        int s = a[i] * x + t;
        a[i] = s % 10;
        t = s / 10;
    }
    // 注意t不为0的情况，这个是不能直接存到下一位
    while (t > 0) {
        a[len++] = t % 10;
        t /= 10;
    }
}




int n;
int main() {
    cin >> n;
    a[0] = 1; // 表示2^0
    for (int i = 1; i <= n; i++) {
        // 本质上 让a中的每一位 * 2 ，乘以n次
        fun(i);

        // 高精度加法，将每次的结果加起来！！！
        // fun2();


    }
    // 输出从len-1的位置直到0
    for (int i = len - 1; i >= 0; i--) {
        cout << a[i];
    }
    return 0;
}
