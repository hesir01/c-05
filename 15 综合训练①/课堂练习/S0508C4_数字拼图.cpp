// 思路：字符串拼接贪心（自定义排序）
// 1. 问题：给定 n 个数字卡片，把它们按某种顺序从左到右拼成一个数，要求拼出的数尽可能大。
// 2. 不能简单地按数值从大到小排（例如 3、32、321 直接比大小会排成 321,32,3，拼出 321323，并非最大）。
// 3. 正确做法：把每个数字当成字符串，自定义比较——对两个字符串 x、y，
//    拼接后 "x+y" 与 "y+x" 谁更大，就把谁放前面。即若 x+y > y+x，则 x 应排在 y 前面。
// 4. 这样排序后依次拼接，得到的就是能拼出的最大数。
// 5. 拼出的数可能非常长（n<=1000，每张卡最多10位），必须用字符串处理，不能直接转整数；数组下标从 1 开始。

#include <bits/stdc++.h>
using namespace std;

string s[1005];   // s[1..n]

// 自定义比较：x 应排在 y 前面，当且仅当 x+y > y+x（字典序更大）
bool cmp(const string& x, const string& y) {
    return x + y > y + x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> s[i];
    }
    sort(s + 1, s + n + 1, cmp);   // 按拼接后字典序从大到小
    string ans;
    for (int i = 1; i <= n; ++i) {
        ans += s[i];       // 依次拼接
    }
    cout << ans << "\n";
    return 0;
}
