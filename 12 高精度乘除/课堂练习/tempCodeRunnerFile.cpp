#include <bits/stdc++.h>
using namespace std;
int a[100000],s[100000];  // 2^100 , 大概就是30多位        100！ 3万位

int len = 1; // 存结果的长度
int lens = 0; // 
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
/**
 * 
 * 10+10 = 20    99 + 99  = 198
 * 高精度加法的位数最多比最大的那个数的位数多一位 那我们在计算高精度加法的时候，是不是要找到两个数中谁的位数更长
 * 
 * 
 * 
 */

void fun2(){
    // 第一步是找到长度的最大值
    lens = max(len,lens); 
    cout << lens << endl;
    // 知道了谁长以后，我的加法是不是一定要加到lens这个位置来
    int t = 0; // 存进位
    for(int i = 0; i< lens; i++){
        int sum = a[i] + s[i] + t;
        s[i] = sum % 10;
        t = sum / 10;
    }
    //这里的T肯定是一个一位数 
    if(t > 0){
        s[lens++] = t; 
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
        fun2();
    }
    // 输出从len-1的位置直到0
    for (int i = lens - 1; i >= 0; i--) {
        cout << s[i];
    }
    return 0;
}
