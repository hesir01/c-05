# C++ 链表 完全详解手册（GESP 5 级全考点）

> 面向**零基础小白**：假设你只学过变量、if、循环、函数，其他什么都不会。
> 每个概念、每个符号、每一行代码都解释，不跳步。
> 内容按**由浅入深**排列，覆盖 GESP 5 级链表全部考点。

---

## 目录

1. 链表是什么
2. 三个前置知识（结构体 / 指针 / new 与 delete）
3. 结点的定义
4. 头指针 head 与空链表
5. 创建结点、连接结点
6. 遍历链表（打印 / 求长度 / 查找）
7. 建表：头插法与尾插法
8. 插入结点（头部 / 尾部 / 指定值后 / 指定位置）
9. 删除结点（头 / 尾 / 指定值 / 删所有 / 虚拟头结点）
10. 反转链表（迭代 + 递归）
11. 合并两个有序链表
12. 释放整个链表
13. 双向链表
14. 循环链表与约瑟夫问题
15. 判断链表是否有环（快慢指针）
16. 链表 vs 数组（复杂度对比）
17. 每个操作的复杂度
18. 易错点大总结
19. GESP 5 级：链表怎么考、考点清单

---

### 读代码前的约定（先看这里，避免"凭空出现"）

下面所有代码片段，默认都已经写好了这几行：

```cpp
#include <iostream>      // 提供 cout、endl（打印输出）
#include <string>        // 提供 string（字符串）
using namespace std;     // 省略 std:: 前缀
```

并且已经定义了第 3 节的 `ListNode`。否则 `cout`、`string`、`ListNode` 都是"凭空出现"的，编译会报错。每个片段里出现的 `head`、`cur`、`node`、`x` 等变量，要么是前面定义好的，要么是函数参数，都会讲清楚。

---

## 1. 链表是什么

### 1.1 用排队来理解

想象一列排队的人：

```
小明 ──> 小红 ──> 小刚 ──> (后面没人了)
```

- 每个人只记得"**我后面站的是谁**"。
- 只要记住**站在最前面的人（小明）**，就能顺着一个个问过去，找到队伍里的任何人。
- 最后一个人（小刚）的"后面"是空的，表示队伍结束。

链表就是把这个队伍"数字化"：

| 排队 | 链表 |
|------|------|
| 一个人 | 一个**结点**（Node） |
| 这个人是谁（名字/学号） | 结点的**数据域**（val） |
| "我后面站的是谁" | 结点的**指针域**（next） |
| 站在最前面的人 | **头指针**（head） |
| 后面没人了 | **空指针**（nullptr） |

### 1.2 为什么需要链表（对比数组）

数组像"一列固定的座位"，所有人都必须**挨着坐成一排**：

- 好处：可以直接说"我要找第 5 个座位的人"，立刻找到（随机访问快）。
- 坏处：想让一个人插到中间，后面的所有人都得往后挪一个座位（插入慢）。

链表像"大家散开站，每人记着自己后面是谁"：

- 好处：插一个人进来，只要改两句话（"新来的，你后面站他""前面那个人，你后面站新来的"），不用挪动别人。
- 坏处：要找人，只能从第一个人开始一个个往后问（查找慢）。

**一句话**：数组适合"经常查、不常改"；链表适合"经常插删、不常随机查"。

---

## 2. 三个前置知识

### 2.1 结构体 struct —— 把几样东西打包成一个

```cpp
struct Student {
    string name;   // 名字
    int age;       // 年龄
};
```

- `struct` 是"结构体"关键字，意思是"把几种不同类型的数据**打包成一个新类型**"。
- 上面定义了一个叫 `Student` 的新类型，它有两个**成员**：`name` 和 `age`。
- 定义完之后，`Student` 就能像 `int`、`double` 一样拿来声明变量。

```cpp
Student s;        // 声明一个 Student 类型的变量 s
s.name = "小明";   // 用点号 . 访问它的成员
s.age = 12;
```

链表结点也是一种结构体：打包"数据"和"指向下一个的指针"。

### 2.2 指针 —— 存"地址"的变量

每个变量都存在内存里，内存里的每个位置都有一个**编号**，这个编号叫**地址**。

指针就是**专门存地址的变量**。

```cpp
int a = 10;       // a 存数字 10
int* p = &a;      // p 存 a 的地址（& 是"取地址"）
```

| 写法 | 意思 |
|------|------|
| `int* p` | 声明 p 是一个"指向 int 的指针"，即 p 里存的是某个 int 的地址 |
| `&a` | 取变量 a 的地址 |
| `*p` | 通过 p 里存的地址，去访问那个位置上的值 |

```cpp
int a = 10;
int* p = &a;   // p 现在"指向" a
*p = 20;       // 通过 p 找到 a，把 a 改成 20
// 现在 a == 20
```

**两个容易混的 `*`**：

- 声明时 `int* p` 里的 `*`：表示"这是指针"。
- 使用时 `*p` 里的 `*`：表示"通过地址访问值"。

**图画理解**：指针像一根"箭头"，指向某个变量。

```text
  p                a
[地址] ──────>   [ 10 ]
```

### 2.3 new 和 delete —— 手动要内存、还内存

普通变量（如 `int a`）由程序自动管理，但链表结点是**动态创建**的，需要手动申请和释放内存。

```cpp
int* p = new int;   // new：向系统要一块 int 大小的内存，返回地址
*p = 5;             // 通过地址存值
delete p;           // delete：用完了，把内存还给系统
```

- `new int` 做两件事：① 要一块内存；② 返回这块内存的地址。
- `delete p` 把 p 指向的那块内存还回去。**不还的话，内存会越占越多，叫"内存泄漏"**。

链表里：每个结点用 `new` 创建，删除结点时必须 `delete` 释放。

---

## 3. 结点的定义

```cpp
struct ListNode {
    int val;            // 数据域：这个结点装什么数
    ListNode* next;     // 指针域：指向下一个结点
};
```

逐行解释：

| 代码 | 意思 |
|------|------|
| `struct ListNode {` | 定义一个叫 ListNode 的结构体，就是"结点" |
| `int val;` | 数据域，装一个整数。val 是 value 的缩写 |
| `ListNode* next;` | 指针域，类型是 `ListNode*`，指向**下一个结点** |
| `};` | 结构体结束 |

**关键理解**：`next` 的类型是 `ListNode*`，意思是"指向另一个和自己一模一样的结点"。这正是"我后面站的是谁"。

### 加一个构造函数（创建结点更方便）

```cpp
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}   // 构造函数
};
```

`ListNode(int x) : val(x), next(nullptr) {}` 是**构造函数**，作用：写 `ListNode(5)` 就自动创建一个 `val=5`、`next=nullptr` 的结点。

- `val(x)`：把数据域设成传进来的 x
- `next(nullptr)`：指针域先设为空，表示"暂时没有下一个"

**`nullptr`**：空指针，表示"不指向任何东西"，专门用来表示链表结尾。**注意区分**：`nullptr` 表示空，不是数字 0 的意思（虽然数值上它是 0）。

> 竞赛提示：题目数据大时，把 `int` 换成 `long long`，其余不变。

---

## 4. 头指针 head 与空链表

```cpp
ListNode* head = nullptr;   // head 是一个指针，指向第一个结点；现在是空链表
```

- **head 不是结点**，它只是一个指针变量，存"第一个结点的地址"。
- 链表里一切操作都从 head 出发。
- `head == nullptr` 表示链表是空的（一个人都没有）。

```text
空链表:   head ──> (空)
```

```text
非空:     head ──> [1] ──> [2] ──> [3] ──> nullptr
```

**为什么必须先记住 head？** 因为链表的结点是靠 next 串起来的，如果连"第一个人是谁"都不知道，就一个结点都找不到了。**head 丢了，整条链表就丢了。**

---

## 5. 创建结点、连接结点

### 5.1 创建第一个结点

```cpp
ListNode* node = new ListNode(5);
```

拆开看：

1. `new ListNode(5)`：要一块内存，创建一个 `val=5`、`next=nullptr` 的结点，返回地址。
2. `ListNode* node`：用指针 node 存下这个地址。

```text
node ──> [ 5 | nullptr ]
```

### 5.2 连接两个结点

```cpp
ListNode* a = new ListNode(1);
ListNode* b = new ListNode(2);

a->next = b;      // 关键：让 a 的 next 指向 b
```

**`a->next` 是什么？**

- `a->next` 等价于 `(*a).next`。
- 拆解：`*a` 是"通过 a 的地址找到那个结点"，`.next` 是"取这个结点的 next 成员"。
- `->` 就是"指针访问成员"的快捷写法。

执行 `a->next = b` 后：

```text
a ──> [ 1 | ● ]──> [ 2 | nullptr ]
                 ↑
                 b 指向这里
```

现在从 a 出发能走到 b，这就是两个结点的链表。让它有"头"：

```cpp
ListNode* head = a;   // head 指向第一个结点 a
```

---

## 6. 遍历链表

遍历 = 从 head 出发，一个结点一个结点地访问，直到遇到 nullptr。

### 6.1 打印所有结点

**前提**：`head` 必须先定义好（就是第 5 节末尾的 `ListNode* head = a;`）。链表为空时 `head == nullptr`，下面的循环一次都不执行，天然安全；但如果 `head` 没定义或没初始化就直接用，就是野指针，会崩溃或出现未定义行为。

```cpp
ListNode* cur = head;             // cur 先指向第一个结点
while (cur != nullptr) {          // 只要 cur 还指着结点，就继续
    cout << cur->val << " ";      // 打印当前结点的值
    cur = cur->next;              // cur 顺着 next，走到下一个结点
}
```

逐行：

| 代码 | 意思 |
|------|------|
| `ListNode* cur = head;` | 用一个"游标"cur，先站在第一个结点上 |
| `while (cur != nullptr)` | 游标还没走到"空"，就循环 |
| `cout << cur->val;` | 打印当前结点数据 |
| `cur = cur->next;` | **游标跳到下一个结点**（关键） |

**cur 是什么？** cur 是 current（当前）的缩写，就是一根"手指"，指向正在看的结点。它**不是链表的一部分**，只是一个普通指针变量。链表只能从 head 走，所以必须用一根手指一格一格挪。

**最常见错误**：循环条件写成 `while (cur->next != nullptr)`，这样会**漏掉最后一个结点**。记住：判断"当前结点还在不在"用 `cur`。

### 6.2 求链表长度

```cpp
int length = 0;
ListNode* cur = head;
while (cur != nullptr) {
    length++;         // 数一个加一
    cur = cur->next;
}
```

### 6.3 查找某个值是否存在

```cpp
bool find(ListNode* head, int x) {
    ListNode* cur = head;
    while (cur != nullptr) {
        if (cur->val == x) return true;   // 找到了
        cur = cur->next;
    }
    return false;                          // 走到底都没找到
}
```

---

## 7. 建表：头插法与尾插法

"建表"就是往空链表里一个个插入结点，形成一条链表。有两种常见方式，**结果顺序不同，这是考点**。

### 7.1 头插法（每次插到最前面）

```cpp
ListNode* head = nullptr;
for (int i = 1; i <= 3; i++) {
    ListNode* node = new ListNode(i);
    node->next = head;   // 新结点指向当前的头
    head = node;         // 新结点变成新的头
}
```

过程（依次插入 1、2、3）：

```text
插 1 后:  head -> [1] -> nullptr
插 2 后:  head -> [2] -> [1] -> nullptr
插 3 后:  head -> [3] -> [2] -> [1] -> nullptr
```

**结论：头插法建出来的链表，顺序是反的**（插入 1,2,3，得到 3,2,1）。

### 7.2 尾插法（每次插到最后面）

```cpp
ListNode* head = nullptr;
ListNode* tail = nullptr;     // tail 始终指向最后一个结点

for (int i = 1; i <= 3; i++) {
    ListNode* node = new ListNode(i);
    if (head == nullptr) {    // 空链表：新结点既是头也是尾
        head = node;
        tail = node;
    } else {
        tail->next = node;    // 原来最后一个的 next 指向新结点
        tail = node;          // tail 更新为新结点
    }
}
```

过程：

```text
插 1 后:  head -> [1] -> nullptr        (tail 指向 1)
插 2 后:  head -> [1] -> [2] -> nullptr (tail 指向 2)
插 3 后:  head -> [1] -> [2] -> [3] -> nullptr
```

**结论：尾插法建出来的链表，顺序不变**。

**考点对比**：

| | 头插法 | 尾插法 |
|--|--------|--------|
| 插入位置 | 每次插最前面 | 每次插最后面 |
| 结果顺序 | 与输入相反 | 与输入相同 |
| 需要额外变量 | 不需要 | 需要一个 tail 指针 |

> 为什么尾插法需要 tail？因为如果不记着"最后一个人是谁"，每次尾插都得从 head 走到底，很慢。tail 让我们 O(1) 就能找到尾部。

---

## 8. 插入结点

插入的本质：**改两个结点的 next**。口诀：**先接后继，再改前驱**。

### 8.1 在指定值的结点后面插入

场景：链表是 `1 -> 2 -> 3`，在值为 2 的结点后面插入 99，变成 `1 -> 2 -> 99 -> 3`。

**第一步：先找到值为 2 的结点，让 cur 指向它。**

```cpp
ListNode* cur = head;
while (cur != nullptr && cur->val != 2) {   // 没找到 2 就继续走
    cur = cur->next;
}
// 循环结束，cur 指向值为 2 的结点
if (cur == nullptr) return;   // 没找到 2，直接结束，否则下面 cur->next 会崩
```

**第二步：插入。**

```cpp
ListNode* node = new ListNode(99);
node->next = cur->next;   // ① 新结点的 next，先接上 cur 原本指向的 3
cur->next = node;         // ② cur 的 next，改为指向新结点
```

图画：

```text
插入前:  [1] -> [2] -> [3]
                    ↑
                   cur

① node->next = cur->next:
        [99] ──────> [3]

② cur->next = node:
        [1] -> [2] -> [99] -> [3]
```

**为什么顺序不能反？** 若先 `cur->next = node`，cur 原来指向 3 的"绳子"就断了，3 再也找不到，内存泄漏。所以**必须先接后继（①），再改前驱（②）**。

### 8.2 在头部插入（插到最前面）

头结点没有前驱，直接改 head：

```cpp
// x 是要插入的值（例如 99）
ListNode* node = new ListNode(x);
node->next = head;   // 新结点指向旧头
head = node;         // 新结点成为新头
```

### 8.3 在尾部插入（插到最后面）

```cpp
// 前提：x 是要插入的值。空链表和非空链表分开处理：
if (head == nullptr) {              // 空链表：新结点直接当头
    head = new ListNode(x);
} else {
    ListNode* cur = head;
    while (cur->next != nullptr) {   // 条件用 cur->next，因为要停在最后一个
        cur = cur->next;
    }
    cur->next = new ListNode(x);     // 最后一个结点的 next 指向新结点
}
```

**注意**：条件用 `cur->next != nullptr`（不是 `cur`），因为要停在**最后一个结点**，而不是走到空。

### 8.4 在指定位置插入（第 pos 个位置）

```cpp
// 在第 pos 个结点后面插入 x（pos 从 1 开始数）
ListNode* cur = head;
for (int i = 1; i < pos && cur != nullptr; i++) {
    cur = cur->next;          // 走 pos-1 步，cur 落到第 pos 个结点
}
if (cur == nullptr) return;   // 位置超出范围
ListNode* node = new ListNode(x);
node->next = cur->next;
cur->next = node;
```

---

## 9. 删除结点

删除的本质：**让前一个结点"绕过"要删的结点，再释放它**。口诀：**先记住目标，再改绳子，最后 delete**。

### 9.1 删除指定值的结点（第一个）

链表 `1 -> 2 -> 3`，删掉 2：

```cpp
// 第一步：找到要删结点的"前一个"
ListNode* cur = head;
while (cur->next != nullptr && cur->next->val != 2) {
    cur = cur->next;
}
// 循环结束，cur->next 就是要删的结点（值为 2）
if (cur->next == nullptr) return;   // 没找到 2，直接结束，否则下面会崩

// 第二步：删除
ListNode* tmp = cur->next;   // ① 先记住要删的结点
cur->next = tmp->next;       // ② 让 cur 越过 tmp，直接指向 tmp 的下一个
delete tmp;                  // ③ 释放内存
```

图画：

```text
删除前:  [1] -> [2] -> [3]
         ↑
        cur

① tmp = cur->next:   tmp 指向 [2]
② cur->next = tmp->next:   [1] -> [3]   （[2] 被甩出，但 tmp 还记得）
③ delete tmp:        释放 [2]
```

### 9.2 删除头结点（特殊情况！）

删中间结点时，我们改的是"前一个结点的 next"。但**头结点没有前一个**，所以只能直接改 head：

```cpp
if (head != nullptr && head->val == 2) {   // 先判非空，再判值
    ListNode* tmp = head;    // 记住旧头
    head = head->next;       // head 跳到下一个
    delete tmp;              // 释放旧头
}
```

**这就是为什么删头结点要单独写一段特判**。

### 9.3 虚拟头结点（dummy head）—— 省掉特判的技巧

给链表前面人为加一个"不装数据的哨兵结点"，让头结点也有了前驱，删除逻辑就统一了：

```cpp
ListNode* dummy = new ListNode(0);   // 哨兵，值随便
dummy->next = head;                  // 哨兵指向真正的头

// x 是要删的值。从 dummy 出发，删任何结点（包括原来的头）都统一：
ListNode* cur = dummy;
while (cur->next != nullptr && cur->next->val != x) {
    cur = cur->next;
}
if (cur->next != nullptr) {
    ListNode* tmp = cur->next;
    cur->next = tmp->next;
    delete tmp;
}

head = dummy->next;   // 操作完，把真正的头拿回来
delete dummy;         // 哨兵用完释放
```

**dummy 的价值**：把所有"删头"的特殊情况变成普通情况，代码不用 if 特判，不易错。很多链表题（合并、删除）都会用这个技巧。

### 9.4 删除所有值为 x 的结点

```cpp
ListNode* dummy = new ListNode(0);
dummy->next = head;
ListNode* cur = dummy;
while (cur->next != nullptr) {
    if (cur->next->val == x) {        // 下一个就是要删的
        ListNode* tmp = cur->next;
        cur->next = tmp->next;        // 绕过它
        delete tmp;                   // 注意：这里 cur 不要前进！因为新的 cur->next 可能也是 x
    } else {
        cur = cur->next;              // 不是要删的，才前进
    }
}
head = dummy->next;
delete dummy;
```

**易错点**：删掉一个后，`cur` **不要**往前走，因为紧跟着的下一格可能还是 x，要继续判断。

### 9.5 删除尾结点

```cpp
// 前提：链表至少有两个结点。空链表 / 只有一个结点时，删尾等于"清空链表"，要单独处理：
if (head == nullptr) return;
if (head->next == nullptr) { delete head; head = nullptr; return; }

// 找倒数第二个结点
ListNode* cur = head;
while (cur->next->next != nullptr) {   // 停在倒数第二个
    cur = cur->next;
}
delete cur->next;        // 释放尾结点
cur->next = nullptr;     // 倒数第二个变成新的尾
```

**易错点**：删尾后，新尾结点的 `next` 必须设成 `nullptr`，否则它悬空指向已释放的内存（野指针）。

---

## 10. 反转链表

把 `1 -> 2 -> 3` 变成 `3 -> 2 -> 1`。

### 10.1 迭代法（三指针）

```cpp
ListNode* reverse(ListNode* head) {
    ListNode* prev = nullptr;   // 已经反转好的部分
    ListNode* cur = head;       // 正在处理的结点

    while (cur != nullptr) {
        ListNode* next = cur->next;   // ① 先存下 cur 后面的结点（防止断链）
        cur->next = prev;             // ② 让 cur 的绳子掉头，指向前一个
        prev = cur;                   // ③ prev 前进一步
        cur = next;                   // ④ cur 前进一步
    }
    return prev;                      // prev 就是新的头
}
```

逐轮画图（1->2->3）：

```text
初始:  prev=null, cur=1

第1轮: next存2；1->next=null；prev=1；cur=2
       [1]->null      cur->[2]->[3]->null
        ↑
       prev

第2轮: next存3；2->next=1；prev=2；cur=3
       [2]->[1]->null      cur->[3]->null
        ↑
       prev

第3轮: next=null；3->next=2；prev=3；cur=null（结束）
       [3]->[2]->[1]->null
        ↑
       prev（新头）
```

**核心**：反转就是"把每根绳子都掉个头"。`prev/cur/next` 三个指针像三只脚交替前进。

**为什么 ① 必须先用 next 存下来？** 因为 ② 会改掉 `cur->next`，如果不提前保存，就再也找不到原来的下一个结点了。

### 10.2 递归法

```cpp
ListNode* reverseRec(ListNode* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;                       // 空链表或只剩一个结点，直接返回
    }
    ListNode* newHead = reverseRec(head->next);  // 先把后面部分反转好

    head->next->next = head;   // 让后一个结点反过来指向自己
    head->next = nullptr;      // 自己变成新的尾，next 置空

    return newHead;             // 新的头一直向上传
}
```

理解要点：

- 递归"先一路走到最后一个结点"，再往回一层层反转。
- `head->next->next = head` 意思是"让我后面的结点，反过来指向我"。
- `head->next = nullptr` 是为了让原来的头最后变成尾。

> 递归难理解很正常，GESP 5 级要求"能分析递归"，建议先看懂迭代版，递归版理解思路即可。

---

## 11. 合并两个有序链表

把两个**已经排好序**的链表合并成一个有序链表（升序）。

```cpp
ListNode* merge(ListNode* a, ListNode* b) {
    ListNode dummy(0);          // 哨兵结点（注意：这里是栈上的普通变量，用 & 取地址）
    ListNode* tail = &dummy;    // tail 指向结果链表的最后一个结点

    while (a != nullptr && b != nullptr) {
        if (a->val <= b->val) {      // a 的小，接 a
            tail->next = a;
            a = a->next;
        } else {                     // b 的小，接 b
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;           // tail 前进一步
    }

    // 一个链表走完了，把另一个剩下的整段接上
    tail->next = (a != nullptr) ? a : b;

    return dummy.next;   // 哨兵后面才是真正的头
}
```

图解思路：

```text
a: 1 -> 3 -> 5
b: 2 -> 4

每次比较 a 和 b 的头，小的那个接到结果尾部：
1 < 2 接 1；3 > 2 接 2；3 < 4 接 3；5 > 4 接 4；b 空了，接上 a 剩余的 5
结果: 1 -> 2 -> 3 -> 4 -> 5
```

**要点**：

- 用 dummy 哨兵，省掉"第一个结点"的特判。
- 合并是"从小到大挑"，像洗牌时两张两张比大小。

---

## 12. 释放整个链表（防止内存泄漏）

```cpp
void clear(ListNode*& head) {   // & 是"引用"，见下面的解释
    while (head != nullptr) {
        ListNode* tmp = head;   // 记住当前头
        head = head->next;      // head 先前进
        delete tmp;             // 再释放刚才的
    }
}
```

**`ListNode*& head` 里的 `&` 是什么？** 是**引用**（reference），和第 2.2 节"取地址"的 `&` 是两回事。意思是：参数 `head` 不是复制一份，而是**直接借用调用者传进来的那个变量**，所以函数里把 `head` 改成 `nullptr`，外面的 head 也跟着变。若写成 `ListNode* head`（不带 &），改的只是副本，外面的 head 还指着已释放的内存，变成野指针。

**顺序不能反**：必须先让 head 前进，再 delete，否则先删掉 head，就找不到下一个结点了。

> 竞赛里程序很快结束，操作系统会回收内存，很多人不释放也能过；但**养成释放的习惯**是好事，写工程代码时必须释放。

---

## 13. 双向链表

单向链表只有一个 `next`，只能往前走；双向链表每个结点有**两个指针**，能往前走也能往后走。

### 13.1 结构

```cpp
struct DListNode {
    int val;
    DListNode* prev;   // 指向前一个结点
    DListNode* next;   // 指向后一个结点
    DListNode(int x) : val(x), prev(nullptr), next(nullptr) {}
};
```

```text
nullptr <- [1] <-> [2] <-> [3] -> nullptr
```

### 13.2 在某个结点后面插入

```cpp
void insertAfter(DListNode* cur, int x) {
    DListNode* node = new DListNode(x);
    node->next = cur->next;   // 新结点接后继
    node->prev = cur;         // 新结点接前驱

    if (cur->next != nullptr) {
        cur->next->prev = node;   // 后继的 prev 指向新结点
    }
    cur->next = node;             // 前驱的 next 指向新结点
}
```

**注意**：双向链表插删要**同时维护 prev 和 next 两根绳子**，比单向多改一两步，最容易漏。

### 13.3 删除某个结点（已知结点本身，O(1)）

```cpp
void removeNode(DListNode* cur) {
    if (cur->prev != nullptr) cur->prev->next = cur->next;   // 前驱绕过
    if (cur->next != nullptr) cur->next->prev = cur->prev;   // 后继绕过
    delete cur;
}
```

**这是双向链表最大的优势**：删除时**不需要先找到前驱**（因为每个结点自己就知道前驱是谁），所以删除一个已知结点是 O(1)。单向链表删结点必须 O(n) 先找到前驱。

**考点**：

| | 单向链表 | 双向链表 |
|--|---------|---------|
| 指针数 | 1 个（next） | 2 个（prev + next） |
| 删除已知结点 | O(n)（要先找前驱） | O(1) |
| 内存开销 | 小 | 大（多存一个指针） |

---

## 14. 循环链表与约瑟夫问题

### 14.1 结构

普通链表最后结点的 next 是 nullptr；循环链表的**最后一个结点 next 指向第一个结点**，形成一个环：

```text
head -> [1] -> [2] -> [3] -+
         ^                  |
         +------------------+
```

**考点**：遍历循环链表**不能再用 `cur != nullptr` 当结束条件**（永远走不到 nullptr，会死循环）。要用"回到 head"来判断一圈结束：

```cpp
ListNode* cur = head;
do {
    cout << cur->val << " ";
    cur = cur->next;
} while (cur != head);   // 走回 head，一圈结束
```

### 14.2 约瑟夫问题

经典题：n 个人围成一圈，从 1 开始报数，报到 k 的人出列，下一个人继续从 1 报，直到只剩一个人。问最后剩下的是谁。

```cpp
int josephus(int n, int k) {
    // 1. 建循环链表 1..n
    ListNode* head = new ListNode(1);
    ListNode* cur = head;
    for (int i = 2; i <= n; i++) {
        cur->next = new ListNode(i);
        cur = cur->next;
    }
    cur->next = head;      // 首尾相连成环

    // 2. 模拟报数删除
    ListNode* prev = cur;   // prev 指向 head 的前一个（即最后一个结点）
    ListNode* p = head;
    while (p->next != p) {          // 只剩一个结点（自己指向自己）时结束
        for (int i = 1; i < k; i++) {  // 数 k-1 步，p 落到第 k 个
            prev = p;
            p = p->next;
        }
        prev->next = p->next;   // 删掉 p
        delete p;
        p = prev->next;         // 从下一个人继续
    }

    int ans = p->val;
    delete p;
    return ans;
}
```

**要点**：

- `prev` 永远跟在 `p` 前面，删 p 时好改绳子。
- 结束条件 `p->next == p`：环里只剩一个结点时，它指向自己。

---

## 15. 判断链表是否有环（快慢指针）

**快慢指针**（也叫 Floyd 判圈）：两个指针从 head 出发，慢的一次走 1 步，快的一次走 2 步。如果有环，快的一定会追上慢的（两者相遇）；如果没环，快的先走到 nullptr。

```cpp
bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;          // 慢的走 1 步
        fast = fast->next->next;    // 快的走 2 步
        if (slow == fast) return true;   // 追上了，有环
    }
    return false;   // fast 走到头，无环
}
```

**为什么快慢指针一定会相遇？** 有环时，快指针每轮比慢指针多走 1 步，相当于在环里"追"慢指针，差距每轮缩小 1，最终必然追上。

**注意**：`while` 条件要同时判 `fast != nullptr` 和 `fast->next != nullptr`，因为 `fast` 一次走 2 步，`fast->next` 也可能为空。

> 这个知识点在 GESP 5 级属于"了解"级别，但快慢指针是常考的经典技巧。

---

## 16. 链表 vs 数组（复杂度对比）

**这是 GESP 5 级选择/判断题必考，务必背熟。**

| 操作 | 数组 | 链表 |
|------|------|------|
| 随机访问（找第 i 个） | O(1) | O(n) |
| 在头部插入/删除 | O(n)（要挪所有） | O(1) |
| 在尾部插入/删除 | O(1)（有记录时） | O(1)（有 tail 时）/ O(n)（没 tail） |
| 在中间插入/删除 | O(n)（要挪后面所有） | O(1)（已知位置时） |
| 查找某个值 | O(n) | O(n) |
| 内存 | 连续，缓存友好，但可能浪费 | 分散，多存指针，有额外开销 |
| 扩容 | 要整体复制 | 不需要，随时加 |

**一句话结论**：

- 频繁**随机访问** → 选数组。
- 频繁**插入/删除** → 选链表。
- 数据量**固定且不大** → 数组更简单。

---

## 17. 每个操作的复杂度

| 操作 | 复杂度 | 原因 |
|------|--------|------|
| 遍历 / 查找 / 求长度 | O(n) | 要从头一个个走 |
| 头部插入 / 删除 | O(1) | 只改 head |
| 尾部插入（有 tail） | O(1) | tail 直接指向尾部 |
| 尾部插入（无 tail） | O(n) | 要走到尾 |
| 尾部删除 | O(n) | 要找到倒数第二个 |
| 中间插入 / 删除（已知位置） | O(1) | 只改几个指针 |
| 中间插入 / 删除（需先找到位置） | O(n) | 找位置要遍历 |
| 反转 | O(n) | 每个结点处理一次 |

**"O" 是什么？** O(大 O 记法)表示"数据量变大时，运行时间怎么增长"：

- O(1)：不管数据多大，时间不变（最快）。
- O(n)：数据翻倍，时间也翻倍。
- O(n²)：数据翻倍，时间变 4 倍（慢）。

GESP 5 级要求会估复杂度，记住上面这几档就够了。

---

## 18. 易错点大总结

| 坑 | 后果 | 怎么避免 |
|----|------|---------|
| 插入时先改前驱再接后继 | 后面的结点丢失、内存泄漏 | 先接后继，再改前驱 |
| 删除时先 delete 再访问 | 野指针，程序崩溃 | 先记住目标 → 改绳子 → 最后 delete |
| 删结点只改指针忘了 delete | 内存泄漏 | 删必 delete |
| 遍历条件写 `cur->next` | 漏掉最后一个结点 | 条件是 `cur != nullptr` |
| 空链表直接操作 | 崩溃 | 操作前判 `head == nullptr` |
| 删头结点不特判 | 逻辑错误 | 用 dummy head 或单独特判 |
| 删尾后不把 next 置空 | 野指针 | 新尾的 next 设 nullptr |
| 循环链表用 nullptr 判断结束 | 死循环 | 用"回到 head"判断 |
| 双向链表少改一个指针 | 链表断裂 | prev 和 next 都改 |
| 忘记释放整个链表 | 内存泄漏 | 循环 delete |

---

## 19. GESP 5 级：链表怎么考、考点清单

### 19.1 GESP 5 级官方对链表的要求（原话）

> 掌握链表的**创建、插入、删除、遍历和反转**操作，理解**单链表、双链表、循环链表**的区别。

### 19.2 链表考点清单（按重要度排序）

1. **链表 vs 数组的复杂度对比** —— 选择/判断必考，背熟第 16 节的表。
2. **三种链表的区别** —— 单/双/循环各自特点（第 13、14 节）。
3. **头插法 vs 尾插法** —— 结果顺序一个反一个正（第 7 节）。
4. **插入/删除的指针操作顺序** —— 画图题、判断"哪句代码对"（第 8、9 节）。
5. **反转链表** —— 迭代三指针（第 10 节）。
6. **边界情况** —— 空链表、删头、删尾、删所有指定值（第 9 节）。
7. **虚拟头结点（dummy）** —— 简化删除/合并的常用技巧（第 9、11 节）。
8. **快慢指针判环** —— 了解级别，经典技巧（第 15 节）。
9. **约瑟夫问题** —— 循环链表的经典应用（第 14 节）。

### 19.3 考试怎么出

- **选择/判断题**：考概念和指针操作。例如"删除结点 p 需要先找到什么？""头插法建表后的顺序？""链表随机访问的复杂度？"
- **编程题**：链表单独出大题较少，更多是选择题；编程题可能考**约瑟夫问题（循环链表）**，或链表配合其他知识。

### 19.4 备考建议

- 链表在 5 级里是"**送分项**"：概念题性价比高，务必不丢分。
- **但 5 级真正的重心**（决定过不过）是另外几块：**初等数论、高精度、二分答案、分治（归并/快排）、递归**——这四块是编程题主力，占 50 分的大头。
- 所以：链表**概念题刷到不丢分**，时间更多留给数论、高精度、二分、分治。

---

## 附：一句话总结

> 链表 = 一个个用 `new` 造出来的结点，每个结点装着**数据**和一根指向下一个结点的**指针**。遍历就是顺着指针走；插入删除就是**改指针**，但改之前一定要**先记住绳子的另一端**，否则就断了。
