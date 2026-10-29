/*
 * 题目：多路归并（S0522C7）
 * 思路：
 * 1. k（<=10）个升序数组合并成一个有序数组。
 * 2. 用"记录各路当前指针 + 每轮扫最小"的数组法：
 *    先把所有元素存进同一个大数组 arr（用 start[i] 记录第 i 路的起始下标），
 *    指针 pos[i] 表示第 i 路下一个待取元素在 arr 中的下标。
 * 3. 每轮在 k 个还有剩余元素的指针中扫一遍找最小值，输出它并让对应指针后移，
 *    共 total 轮，复杂度 O(total * k) = 2*10^5 * 10，足够快。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXTOTAL = 200005;

int k;                    // 数组路数
int arr[MAXTOTAL];        // 所有元素都存在这里
int startIdx[15];         // 第 i 路的起始下标
int len[15];              // 第 i 路的元素个数
int pos[15];              // 第 i 路当前取到哪了（相对起始下标的偏移）
int total = 0;            // 元素总数
int minVal, minIdx;       // 每轮扫描到的最小值及其所在路

int main() {
    scanf("%d", &k);
    // 1. 读入 k 路数据，全部存进同一数组并记录各路起始位置
    for (int i = 0; i < k; i++) {
        scanf("%d", &len[i]);
        startIdx[i] = total;
        for (int j = 0; j < len[i]; j++) {
            scanf("%d", &arr[total++]);
        }
        pos[i] = 0; // 每路指针归零
    }
    // 2. 多路归并：每轮选出当前最小的元素输出
    int outCnt = 0; // 已输出个数
    bool firstOut = true;
    while (outCnt < total) {
        minIdx = -1;
        for (int i = 0; i < k; i++) {
            if (pos[i] < len[i]) { // 第 i 路还有剩余
                int v = arr[startIdx[i] + pos[i]];
                if (minIdx == -1 || v < minVal) {
                    minVal = v;
                    minIdx = i;
                }
            }
        }
        if (firstOut) { printf("%d", minVal); firstOut = false; }
        else printf(" %d", minVal);
        pos[minIdx]++; // 3. 对应路指针后移
        outCnt++;
    }
    printf("\n");
    return 0;
}
