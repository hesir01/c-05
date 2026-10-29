#include <bits/stdc++.h>
using namespace std;

/*
思路：
1. 读入一个大整数 n（用字符串保存），因为 n 可达 1000 位，long long 装不下。
2. 把 n 逆序存入 int 数组 a（个位放在下标 0），方便从低位到高位逐位相加。
3. 把要加的 2023 也逆序拆成各位：3、2、0、2，分别加到 a[0]、a[1]、a[2]、a[3]。
4. 逐位相加并处理进位 carry：本位 = (原数字+进位) % 10，新进位 = (原数字+进位) / 10。
5. 若最后还有进位，继续向前写；最后反向输出结果，去掉前导零。
*/

int a[2005];   // 存放 n 的各位（逆序，低位在前）
int ans[2005]; // 存放结果

int main() {
    string s;
    cin >> s;
    int len = s.length();
    // 逆序存 n
    for (int i = 0; i < len; i++) {
        a[i] = s[len - 1 - i] - '0';
    }
    // 2023 逆序为 3 2 0 2
    int add[4] = {3, 2, 0, 2};
    int maxlen = max(len, 4);
    int carry = 0;
    for (int i = 0; i < maxlen; i++) {
        int x = a[i];
        if (i < 4) x += add[i]; // 加上 2023 的对应位
        x += carry;
        ans[i] = x % 10;
        carry = x / 10;
    }
    // 处理剩余进位
    while (carry) {
        ans[maxlen] = carry % 10;
        carry /= 10;
        maxlen++;
    }
    // 去掉前导零后反向输出
    int start = maxlen - 1;
    while (start > 0 && ans[start] == 0) start--;
    for (int i = start; i >= 0; i--) cout << ans[i];
    cout << endl;
    return 0;
}
