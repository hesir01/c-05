#include <bits/stdc++.h>
using namespace std;

/*
思路：
用一个 int 数组 list 存放名单，cnt 记录当前人数（1 基位置对应下标 0~cnt-1）。
按指令操作：
1 x  ：在末尾追加编号 x（push_back）。
2    ：删除末尾编号（pop_back）。
3 k  ：删除第 k 个编号（1 基）：把其后的元素整体前移一位，人数减 1。
4 k x：在第 k 个位置前插入 x：把第 k 个及之后的元素整体后移一位，放入 x，人数加 1。
最后先输出当前名单（空格隔开），再输出一行人数。
*/

int arr[2005];
int cnt = 0;

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> arr[i];
    cnt = n;

    while (m--) {
        int op;
        cin >> op;
        if (op == 1) {            // 末尾追加
            int x; cin >> x;
            arr[cnt++] = x;
        } else if (op == 2) {     // 删除末尾
            cnt--;
        } else if (op == 3) {     // 删除第 k 个
            int k; cin >> k;
            for (int i = k - 1; i < cnt - 1; i++)
                arr[i] = arr[i + 1];
            cnt--;
        } else if (op == 4) {     // 在第 k 个位置前插入 x
            int k, x; cin >> k >> x;
            for (int i = cnt; i >= k; i--) // 元素后移
                arr[i] = arr[i - 1];
            arr[k - 1] = x;
            cnt++;
        }
    }

    // 输出名单
    for (int i = 0; i < cnt; i++) {
        if (i) cout << ' ';
        cout << arr[i];
    }
    cout << endl;
    // 输出人数
    cout << cnt << endl;
    return 0;
}
