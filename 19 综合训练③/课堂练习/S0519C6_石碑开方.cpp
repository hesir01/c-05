/* 题目：石碑开方（S0519C6）
 * 思路：
 * 1. N 最多 300 位，long long 完全装不下，必须高精度。要求的是 floor(sqrt(N))。
 * 2. 用"列竖式开方"（逐位试商）的方法，从高位往低位，每次处理 N 的两位数字：
 *    ① 把余数 rem 乘以 100 再加上这两位，得到本次被开方数；
 *    ② 设目前已经求出的根为 ans，本次要定的是新的一位数字 d（0~9）；
 *    ③ 判断 (20*ans + d) * d 是否不超过 rem，从 d = 9 往下试，第一个满足的就是答案位；
 *    ④ 令 rem 减去 (20*ans + d)*d，把 d 接到 ans 的末尾（即 ans = ans*10 + d）。
 *    注意：试商用的式子里乘 20，而新根只是把 d 接在末尾，两者不要混淆。
 *    这里的 20*ans + d 就是竖式里"已商部分乘 20 再加试商位"的那一步。
 * 3. 因为要处理的数是几百位，所以用数组存"十进制数字串"：dig[0] 是个位，dig[len-1] 是最高位。
 *    只需实现四个小工具：乘一个小整数、加一个小整数、比较大小、大数减大数。
 * 4. 位数处理：N 的位数是奇数时先在最前面补一个 0，这样总能两位一段地取。
 * 5. 最后从高位往低位输出 ans，去掉前导 0（若全为 0 则输出 0）。
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXD = 520;       // 300 位数字，留足空间

int rem[MAXD], remLen;      // 当前余数
int ans[MAXD], ansLen;      // 目前已求出的根
int tmp[MAXD], tmpLen;      // 临时：20*ans + d
int prod[MAXD], prodLen;    // 临时：(20*ans + d) * d

// 去掉高位的 0，并保证至少有一位（len 不小于 1）
void trim(int a[], int &len) {
    while (len > 1 && a[len - 1] == 0) len--;
}

// a = a * k，k 是较小的非负整数
void mulSmall(int a[], int &len, int k) {
    int carry = 0;
    for (int i = 0; i < len; ++i) {
        int v = a[i] * k + carry;
        a[i] = v % 10;
        carry = v / 10;
    }
    while (carry > 0) {             // 处理剩余的进位
        a[len] = carry % 10;
        len++;
        carry /= 10;
    }
    trim(a, len);
}

// a = a + k，k 是较小的非负整数
void addSmall(int a[], int &len, int k) {
    int carry = k;
    int i = 0;
    while (carry > 0 && i < len) {
        int v = a[i] + carry;
        a[i] = v % 10;
        carry = v / 10;
        i++;
    }
    while (carry > 0) {
        a[len] = carry % 10;
        len++;
        carry /= 10;
    }
}

// 比较两个大数：a > b 返回 1，相等返回 0，a < b 返回 -1
int cmpBig(int a[], int la, int b[], int lb) {
    if (la != lb) return la > lb ? 1 : -1;
    for (int i = la - 1; i >= 0; --i) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

// a = a - b（保证 a >= b）
void subBig(int a[], int &la, int b[], int lb) {
    for (int i = 0; i < la; ++i) {
        int bi = (i < lb) ? b[i] : 0;
        a[i] = a[i] - bi;
        if (a[i] < 0) {             // 向前借位
            a[i] += 10;
            a[i + 1] -= 1;
        }
    }
    trim(a, la);
}

// 把 src 复制给 dst
void copyBig(int dst[], int &dl, int src[], int sl) {
    for (int i = 0; i < sl; ++i) dst[i] = src[i];
    for (int i = sl; i < MAXD; ++i) dst[i] = 0;
    dl = sl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    string str;
    cin >> str;
    if (str.size() % 2 == 1) str = "0" + str;   // 补成偶数位，方便两位一取

    remLen = 1;
    rem[0] = 0;
    ansLen = 1;
    ans[0] = 0;

    // 每次处理 N 的两位数字
    for (int i = 0; i < (int)str.size(); i += 2) {
        int two = (str[i] - '0') * 10 + (str[i + 1] - '0');

        // 第一步：余数乘 100 再加上这两位
        mulSmall(rem, remLen, 100);
        addSmall(rem, remLen, two);

        // 第二步：从 9 到 0 试出这一位的数字 d
        for (int d = 9; d >= 0; --d) {
            // tmp = ans * 20 + d
            copyBig(tmp, tmpLen, ans, ansLen);
            mulSmall(tmp, tmpLen, 20);
            addSmall(tmp, tmpLen, d);

            // prod = tmp * d
            copyBig(prod, prodLen, tmp, tmpLen);
            mulSmall(prod, prodLen, d);

            if (cmpBig(prod, prodLen, rem, remLen) <= 0) {
                // 找到了：余数减去 prod，根的末尾接上这一位 d（即 ans = ans*10 + d）
                subBig(rem, remLen, prod, prodLen);
                mulSmall(ans, ansLen, 10);
                addSmall(ans, ansLen, d);
                break;
            }
        }
    }

    // 第三步：从高位往低位输出（去掉前导 0）
    int p = ansLen - 1;
    while (p > 0 && ans[p] == 0) p--;
    for (int i = p; i >= 0; --i) cout << ans[i];
    cout << "\n";
    return 0;
}
