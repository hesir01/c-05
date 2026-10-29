#include <bits/stdc++.h>
using namespace std;
int n;

// 函数干什么？ 讲这个拆出每一位求和
int  fun(int n){

    if(n < 10) return n;
    int s = 0;
    while(n){

        s+= n % 10;
        n= n/10;

    }
    // 交给别人去处理下一个数 s
    return fun(s);
}

int main()
{
    cin >> n;
   cout <<  fun(n);
   

    return 0;
}
