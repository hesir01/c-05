#include <bits/stdc++.h>
using namespace std;
int n, a[20005] ,h ,c = 0;
int main() {
    cin >> n >> h;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    sort(a + 1, a + n + 1, greater<int>());

    // 定义一个变量求当前牛叠的高度
    int s = 0;
    for(int i = 1; i <= n ; i++){
        if(s >= h){
            break;
        }
        s+= a[i]; // 将牛的高度加上
        c++; // 牛数量+1
    }
    cout << c << endl;
    return 0;
}
