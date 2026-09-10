// #include <bits/stdc++.h>
// using namespace std;
// /*
// 思路：
// 1、n 个盘的汉诺塔最少移动次数 f(n) 满足：
//    f(1)=1，f(n)=2*f(n-1)+1，解得 f(n)=2^n-1；
// 2、递归函数 moves(n)：
//    出口：n == 1 时返回 1；
//    否则返回 2*moves(n-1) + 1；
// 3、main 读入 n，输出 moves(n)。
// */
// int n;

// // 递归求 n 个盘的汉诺塔最少移动次数
// long long moves(int k) {
//     if (k == 1)
//         return 1;                // 出口：1 个盘移动 1 次
//     return 2 * moves(k - 1) + 1; // 先移 n-1 个，再移最大盘，再移 n-1 个
// }

// int main() {
//     cin >> n;
//     cout << moves(n) << endl;
//     return 0;
// }

#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、汉诺塔经典递归：
   - 先把上面 n-1 个盘从 A 借助 C 移到 B；
   - 把第 n 个盘从 A 移到 C；
   - 再把 n-1 个盘从 B 借助 A 移到 C；
2、递归函数 hanoi(n, a, b, c)：把 n 个盘从 a 借助 b 移到 c；
   出口：n == 0 时直接返回；
3、main 读入 n，调用 hanoi(n,'A','B','C')，逐行输出移动步骤。
*/
int n, k, cc = 0;

// 递归：把 n 个盘从 a 借助 b 移到 c
void hanoi(int n, char a, char b, char c) {
    if (n == 0)
        return;            // 出口
    hanoi(n - 1, a, c, b); // n-1 个盘 a->b（借助 c）
    // cout << a << " To " << c << endl; // 最大的盘 a->c
    cc++;
    // cout << cc << " ";
    if (cc == k) {
        cout << n << endl;
    }
    hanoi(n - 1, b, a, c); // n-1 个盘 b->c（借助 a）
}

int main() {
    cin >> n >> k;
    hanoi(n, 'A', 'B', 'C');
    return 0;
}
