#include <bits/stdc++.h>
using namespace std;
//函数： 将n个金片从 出发点借助辅助点 移动到 目的地
void fun(int n , char p1, char p2 ,char p3){

    // 边界 
    if(n == 0) return;

    // 1、 前n - 1个金片， 从 p1 借助p2 到 p3
    fun( n-1 , p1, p2 , p3);
    // 2、 将第n个金片从 p1 移动 p2
    cout << p1 << " To " << p2 << endl;
    // 3、  前n - 1个金片，从 p3 借助p2 到 p1 
    fun( n-1 , p3, p2 , p1);
    // 4、 将第n个金片从 p2 移动到 p3
    cout << p2 << " To " << p3 << endl;
    // 5、   前n - 1个金片， 从 p1 借助p2 到 p3
    fun( n-1 , p1, p2 , p3);


}
int n;
int main()
{
 
    cin >> n;
    fun(n,'A','B','C');




    return 0;
}
