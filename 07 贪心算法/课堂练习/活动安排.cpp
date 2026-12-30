#include <bits/stdc++.h>
using namespace std;
// pair<int, int> a[1005];
// a.first
// a.secend
/*

1、用结构体存数据
2、排序规则，以结束时间升序排序
定义一个变量，存上一次的结束时间：last_end = -1;
3、以每一场活动的结束时间为标准，如果下一场活动的开始时间 >=
上一次的结束时间，可以安排,场次c++

输出场次

*/
struct HD {
    int b, e;
} a[1005];
int n, c = 0;
// 以结束时间升序排序
bool cmp(HD h1, HD h2) {
    return h1.e < h2.e; // 返回你想看的结果
}
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i].b >> a[i].e;

    sort(a + 1, a + n + 1, cmp);
    // 定义一个变量，存上一次的结束时间：last_end = -1;
    int le = -1;
    // 3、以每一场活动的结束时间为标准，如果下一场活动的开始时间 >=
    // 上一次的结束时间，可以安排,场次c++
    for (int i = 1; i <= n; i++) {
        if (le <= a[i].b) { // 如果下一场活动的开始时间 >= 上一次的结束时间，可以安排
            c++;      // 表示可以安排活动
            le = a[i].e; // 更新活动结束时间
        }
    }
    cout << c << endl;
    return 0;
}
