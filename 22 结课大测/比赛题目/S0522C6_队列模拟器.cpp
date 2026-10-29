/*
 * 题目：队列模拟器（S0522C6）
 * 思路：
 * 1. 用数组模拟队列：head 指向队首下标，tail 指向"下一个入队位置"，
 *    队中元素个数为 tail - head。
 * 2. push x：que[tail++] = x；pop：若空输出 EMPTY，否则 head++（出队不用真的清数据）；
 *    front：若空输出 EMPTY，否则输出 que[head]。
 * 3. 全部指令处理完后，输出剩余元素个数 tail - head。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXQ = 100005;

int q;                   // 指令条数
long long que[MAXQ * 2]; // 队列数组（元素最多 q 个，开两倍保险）
int head = 0, tail = 0;  // 队首下标、下一个入队位置
char cmd[10];            // 指令字符串
long long x;             // push 的数值

int main() {
    scanf("%d", &q);
    for (int i = 0; i < q; i++) {
        scanf("%s", cmd);
        if (cmd[0] == 'p' && cmd[1] == 'u') {      // push x：入队尾
            scanf("%lld", &x);
            que[tail++] = x;                        // 1. 入队
        } else if (cmd[0] == 'p') {                 // pop：出队
            if (head >= tail) printf("EMPTY\n");    // 队列为空
            else head++;                            // 2. 队首出队
        } else {                                    // front：查询队首
            if (head >= tail) printf("EMPTY\n");    // 队列为空
            else printf("%lld\n", que[head]);       // 3. 输出队首元素
        }
    }
    // 4. 最后输出队列剩余元素个数
    printf("%d\n", tail - head);
    return 0;
}
