// 《链表全知识点详解》配套完整代码
// 编译：g++ -std=c++17 -Wall 链表_全操作参考代码.cpp -o list
// 运行：./list   （所有自测通过会打印 "全部自测通过"）
#include <bits/stdc++.h>
using namespace std;

// ================= 一、单链表（指针版） =================
namespace S {
struct Node {
    int val;        // 数据域
    Node* next;     // 指针域：指向下一个节点，nullptr 表示没有
    Node(int x) : val(x), next(nullptr) {}
};

void pushFront(Node*& head, int x);   // 先声明，后面再定义

// 头插法建表：结果顺序与输入相反
Node* buildHead(const vector<int>& a) {
    Node* head = nullptr;
    for (int x : a) pushFront(head, x);
    return head;
}

// 尾插法建表：结果顺序与输入相同
Node* buildTail(const vector<int>& a) {
    Node* head = nullptr;
    Node* tail = nullptr;
    for (int x : a) {
        Node* p = new Node(x);
        if (head == nullptr) head = p;   // 第一个节点
        else tail->next = p;             // 接到尾巴后面
        tail = p;                        // tail 永远指向最后一个节点
    }
    return head;
}

void pushFront(Node*& head, int x) {
    Node* p = new Node(x);
    p->next = head;   // 新节点先牵住原来的头
    head = p;         // 新节点成为新的头
}

void pushBack(Node*& head, int x) {
    Node* p = new Node(x);
    if (head == nullptr) { head = p; return; }   // 空表：新节点就是头
    Node* cur = head;
    while (cur->next != nullptr) cur = cur->next;   // 走到最后一个节点
    cur->next = p;
}

void print(Node* head) {
    for (Node* p = head; p != nullptr; p = p->next) cout << p->val << ' ';
    cout << '\n';
}

int getLength(Node* head) {
    int n = 0;
    for (Node* p = head; p != nullptr; p = p->next) n++;
    return n;
}

Node* find(Node* head, int x) {
    for (Node* p = head; p != nullptr; p = p->next)
        if (p->val == x) return p;
    return nullptr;
}

Node* getKth(Node* head, int k) {
    if (k < 1) return nullptr;
    Node* p = head;
    for (int i = 1; i < k && p != nullptr; i++) p = p->next;   // 走 k-1 步
    return p;
}

void insertAfter(Node* pos, int x) {
    Node* p = new Node(x);
    p->next = pos->next;   // ① 新节点先牵住后继
    pos->next = p;         // ② 前驱再牵住新节点
}

void insertKth(Node*& head, int k, int x) {
    if (k < 1) return;
    Node dummy(0);
    dummy.next = head;
    Node* pre = &dummy;                      // pre 将成为第 k-1 个节点（k=1 时就是 dummy）
    for (int i = 1; i < k; i++) {            // 走 k-1 步
        pre = pre->next;
        if (pre == nullptr) return;          // 链表不够长
    }
    insertAfter(pre, x);
    head = dummy.next;
}

void insertSorted(Node*& head, int x) {
    Node dummy(0);
    dummy.next = head;
    Node* pre = &dummy;
    while (pre->next != nullptr && pre->next->val < x) pre = pre->next;   // 找到第一个 >= x 的节点的前驱
    insertAfter(pre, x);
    head = dummy.next;
}

void eraseAfter(Node* pos) {
    Node* p = pos->next;    // p 是要删的节点（调用者保证它存在）
    pos->next = p->next;    // 前驱跨过 p
    delete p;
}

void popFront(Node*& head) {
    if (head == nullptr) return;
    Node* p = head;
    head = head->next;
    delete p;
}

void popBack(Node*& head) {
    if (head == nullptr) return;
    if (head->next == nullptr) { delete head; head = nullptr; return; }   // 只有一个节点
    Node* pre = head;
    while (pre->next->next != nullptr) pre = pre->next;   // pre 停在倒数第二个
    delete pre->next;
    pre->next = nullptr;                                  // 新的尾节点 next 必须置空
}

void eraseKth(Node*& head, int k) {
    if (k < 1) return;
    Node dummy(0);
    dummy.next = head;
    Node* pre = &dummy;
    for (int i = 1; i < k; i++) {
        pre = pre->next;
        if (pre == nullptr) return;          // 链表没有 k 个节点
    }
    if (pre->next == nullptr) return;
    eraseAfter(pre);
    head = dummy.next;
}

void eraseValue(Node*& head, int x) {
    if (head == nullptr) return;
    if (head->val == x) {                    // 要删的是头节点：没有前驱，只能改 head
        popFront(head);
        return;
    }
    Node* pre = head;                        // pre 的后继是正在检查的节点
    while (pre->next != nullptr && pre->next->val != x) pre = pre->next;
    if (pre->next == nullptr) return;        // 没找到
    eraseAfter(pre);
}

void eraseAll(Node*& head, int x) {
    Node dummy(0);
    dummy.next = head;
    Node* pre = &dummy;
    while (pre->next != nullptr) {
        if (pre->next->val == x) {
            eraseAfter(pre);                 // 删掉后 pre 不动，继续检查新的后继
        } else {
            pre = pre->next;
        }
    }
    head = dummy.next;
}

void clear(Node*& head) {
    while (head != nullptr) popFront(head);
}

Node* reverse(Node* head) {
    Node* pre = nullptr;    // 已经反转好的部分的头
    Node* cur = head;       // 正在处理的节点
    while (cur != nullptr) {
        Node* nxt = cur->next;   // ① 先记住后继
        cur->next = pre;         // ② 调头
        pre = cur;               // ③ pre 前进
        cur = nxt;               // ④ cur 前进
    }
    return pre;                  // 新的头
}

Node* reverseRec(Node* head) {
    if (head == nullptr || head->next == nullptr) return head;
    Node* newHead = reverseRec(head->next);   // 后面那一段已经反转好了，newHead 是新的头
    head->next->next = head;                  // 让后继反过来指向我
    head->next = nullptr;                     // 我变成新的尾
    return newHead;
}

Node* middle(Node* head) {   // 偶数个节点时返回后一个中点
    Node* slow = head;
    Node* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node* kthFromEnd(Node* head, int k) {
    Node* fast = head;
    for (int i = 0; i < k; i++) {
        if (fast == nullptr) return nullptr;   // 长度不足 k
        fast = fast->next;
    }
    Node* slow = head;                         // fast 和 slow 始终相隔 k 个节点
    while (fast != nullptr) {
        fast = fast->next;
        slow = slow->next;
    }
    return slow;
}

bool hasCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;          // 慢指针走 1 步
        fast = fast->next->next;    // 快指针走 2 步
        if (slow == fast) return true;
    }
    return false;                   // fast 走到 nullptr，说明没有环
}

Node* cycleStart(Node* head) {
    Node* slow = head;
    Node* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {                 // 相遇后，一个从 head、一个从相遇点同速前进
            Node* p = head;
            while (p != slow) { p = p->next; slow = slow->next; }
            return p;
        }
    }
    return nullptr;
}

Node* merge(Node* a, Node* b) {
    Node dummy(0);
    Node* tail = &dummy;          // tail 指向结果链表的最后一个节点
    while (a != nullptr && b != nullptr) {
        if (a->val <= b->val) { tail->next = a; a = a->next; }   // 牵 a
        else                   { tail->next = b; b = b->next; }   // 牵 b
        tail = tail->next;
    }
    tail->next = (a != nullptr) ? a : b;   // 把没走完的那条整段接上
    return dummy.next;
}

void dedupeSorted(Node*& head) {   // 删除有序链表中重复的值，每种只留一个
    Node* p = head;
    while (p != nullptr && p->next != nullptr) {
        if (p->next->val == p->val) eraseAfter(p);   // 后继和我重复，删掉后继
        else p = p->next;
    }
}
}  // namespace S

// ================= 二、单链表（数组模拟版） =================
namespace A {
const int MAXN = 1000005;
int val[MAXN];   // val[i]：编号为 i 的节点的值
int nxt[MAXN];   // nxt[i]：编号为 i 的节点的后继编号，0 表示没有
int head = 0;    // 头节点的编号，0 表示空链表
int tail = 0;    // 尾节点的编号，空链表时为 0
int tot = 0;     // 已经用掉的节点编号

int newNode(int x) {
    tot++;
    val[tot] = x;
    nxt[tot] = 0;
    return tot;
}

void insertHead(int x) {
    int p = newNode(x);
    nxt[p] = head;
    head = p;
    if (tail == 0) tail = p;        // 原来是空表，头尾都是它
}

void insertTail(int x) {
    int p = newNode(x);
    if (head == 0) head = p;        // 原来是空表
    else nxt[tail] = p;
    tail = p;
}

void insertAfter(int pos, int x) {  // 在编号 pos 的节点后面插入（pos 必须是已有节点的编号）
    int p = newNode(x);
    nxt[p] = nxt[pos];   // ① 新节点先牵住后继
    nxt[pos] = p;        // ② 前驱再牵住新节点
    if (pos == tail) tail = p;
}

void eraseAfter(int pos) {          // 删除编号 pos 的节点的后继
    int p = nxt[pos];               // 被删节点的编号
    nxt[pos] = nxt[p];
    if (p == tail) tail = pos;
}

void eraseValue(int x) {            // 删除第一个值为 x 的节点
    if (head == 0) return;
    if (val[head] == x) {           // 要删的是头节点
        if (tail == head) tail = 0;
        head = nxt[head];
        return;
    }
    int pre = head;                 // pre 的后继是正在检查的节点
    while (nxt[pre] != 0 && val[nxt[pre]] != x) pre = nxt[pre];
    if (nxt[pre] != 0) eraseAfter(pre);
}

void print() {
    for (int p = head; p != 0; p = nxt[p]) cout << val[p] << ' ';
    cout << '\n';
}

int getKth(int k) {
    if (k < 1) return 0;
    int p = head;
    for (int i = 1; i < k && p != 0; i++) p = nxt[p];
    return p;                       // 不存在时返回 0
}

void reverse() {
    int pre = 0, cur = head;
    while (cur != 0) {
        int nx = nxt[cur];   // ① 先记住后继（注意：不能叫 nxt，会和数组重名）
        nxt[cur] = pre;      // ② 调头
        pre = cur;           // ③ 前进
        cur = nx;            // ④ 前进
    }
    tail = head;
    head = pre;
}
}  // namespace A

// ================= 三、双链表（指针版，带哨兵头节点） =================
namespace D {
struct DNode {
    int val;
    DNode* prev;    // 前驱
    DNode* next;    // 后继
    DNode(int x) : val(x), prev(nullptr), next(nullptr) {}
};

struct DList {
    DNode* head;   // 哨兵头节点：永远存在，不存数据
    DNode* tail;   // 指向最后一个真实节点；空表时 tail == head
};

void init(DList& L) {
    L.head = new DNode(0);
    L.tail = L.head;
}

bool empty(const DList& L) { return L.tail == L.head; }

int size(const DList& L) {
    int n = 0;
    for (DNode* p = L.head->next; p != nullptr; p = p->next) n++;
    return n;
}

void print(const DList& L) {             // 从前向后
    for (DNode* p = L.head->next; p != nullptr; p = p->next) cout << p->val << ' ';
    cout << '\n';
}

void printReverse(const DList& L) {      // 从后向前
    for (DNode* p = L.tail; p != L.head; p = p->prev) cout << p->val << ' ';
    cout << '\n';
}

DNode* find(const DList& L, int x) {
    for (DNode* p = L.head->next; p != nullptr; p = p->next)
        if (p->val == x) return p;
    return nullptr;
}

DNode* getKth(const DList& L, int k) {
    if (k < 1) return nullptr;
    DNode* p = L.head->next;
    for (int i = 1; i < k && p != nullptr; i++) p = p->next;
    return p;
}

void pushFront(DList& L, int x) {
    DNode* p = new DNode(x);
    p->next = L.head->next;   // ① 新节点牵住后继
    p->prev = L.head;         // ② 新节点牵住前驱（哨兵）
    if (L.head->next != nullptr) L.head->next->prev = p;   // ③ 原来的第一个节点回头牵住新节点（空表时跳过）
    L.head->next = p;         // ④ 哨兵牵住新节点
    if (p->next == nullptr) L.tail = p;                  // ⑤ 新节点后面没有人，它就是尾（原来是空表）
}

void pushBack(DList& L, int x) {
    DNode* p = new DNode(x);
    p->prev = L.tail;         // ① 新节点牵住前驱（原来的尾）
    L.tail->next = p;         // ② 原来的尾牵住新节点
    L.tail = p;               // ③ tail 后移（新节点的 next 构造时已是 nullptr）
}

void insertAfter(DList& L, DNode* pos, int x) {
    DNode* p = new DNode(x);
    p->next = pos->next;      // ① 新节点牵住后继
    p->prev = pos;            // ② 新节点牵住前驱
    if (pos->next != nullptr) pos->next->prev = p;   // ③ 后继回头牵住新节点（pos 是尾节点时跳过）
    pos->next = p;            // ④ 前驱牵住新节点
    if (pos == L.tail) L.tail = p;                   // ⑤ 插在了末尾，更新 tail
}

void insertBefore(DList& L, DNode* pos, int x) {   // 不需要更新 tail
    insertAfter(L, pos->prev, x);   // 在 pos 前面插入 = 在 pos 的前驱后面插入
}

void insertKth(DList& L, int k, int x) {   // 插入后成为第 k 个节点
    if (k < 1) return;
    DNode* pre = (k == 1) ? L.head : getKth(L, k - 1);   // pre 是第 k-1 个节点（k=1 时是哨兵）
    if (pre == nullptr) return;
    insertAfter(L, pre, x);
}

void erase(DList& L, DNode* p) {   // 删除已知节点，O(1)；p 必须是真实节点，不能是哨兵
    p->prev->next = p->next;    // ① 前驱跨过 p
    if (p->next != nullptr) p->next->prev = p->prev;   // ② 后继回头牵住前驱（p 是尾节点时跳过）
    if (p == L.tail) L.tail = p->prev;                 // ③ 删的是尾节点，tail 退回前驱
    delete p;
}

void eraseKth(DList& L, int k) {
    DNode* p = getKth(L, k);
    if (p != nullptr) erase(L, p);
}

void eraseValue(DList& L, int x) {   // 删除第一个值为 x 的节点
    DNode* p = find(L, x);
    if (p != nullptr) erase(L, p);
}

void eraseAll(DList& L, int x) {
    DNode* p = L.head->next;
    while (p != nullptr) {
        DNode* nxt = p->next;   // 先记住后继，因为 p 可能被删
        if (p->val == x) erase(L, p);
        p = nxt;
    }
}

void popFront(DList& L) {
    if (!empty(L)) erase(L, L.head->next);
}

void popBack(DList& L) {
    if (!empty(L)) erase(L, L.tail);
}

void reverse(DList& L) {
    if (empty(L)) return;
    DNode* first = L.head->next;   // 原来的第一个节点，反转后变成最后一个
    DNode* last = L.tail;          // 原来的尾节点，反转后变成第一个
    for (DNode* p = first; p != nullptr; p = p->prev) swap(p->prev, p->next);   // 每个节点的前驱后继互换
    L.head->next = last;           // 修补边界：哨兵牵住新头
    last->prev = L.head;
    first->next = nullptr;         // 新尾的 next 置空
    L.tail = first;
}

void clear(DList& L) {
    DNode* p = L.head->next;
    while (p != nullptr) {
        DNode* nxt = p->next;
        delete p;
        p = nxt;
    }
    L.head->next = nullptr;
    L.tail = L.head;
}

void destroy(DList& L) {   // 连哨兵一起释放
    clear(L);
    delete L.head;
    L.head = L.tail = nullptr;
}
}  // namespace D

// ================= 四、双链表（数组模拟版） =================
namespace DA {
const int MAXN = 1000005;
int val[MAXN], pre[MAXN], nxt[MAXN];
int head = 0, tail = 0, tot = 0;   // 0 表示空

int newNode(int x) {
    tot++;
    val[tot] = x;
    pre[tot] = nxt[tot] = 0;
    return tot;
}

void insertTail(int x) {
    int p = newNode(x);
    pre[p] = tail;
    if (head == 0) head = p;
    else nxt[tail] = p;
    tail = p;
}

void insertAfter(int pos, int x) {   // 在编号 pos 的节点后面插入
    int p = newNode(x);
    nxt[p] = nxt[pos];
    pre[p] = pos;
    if (nxt[pos] != 0) pre[nxt[pos]] = p;
    nxt[pos] = p;
    if (pos == tail) tail = p;
}

void erase(int p) {   // 删除编号为 p 的节点，O(1)：不需要先找前驱
    if (p == head) head = nxt[p];        // 没有前驱，改 head
    else nxt[pre[p]] = nxt[p];           // 前驱跨过 p
    if (p == tail) tail = pre[p];        // 没有后继，改 tail
    else pre[nxt[p]] = pre[p];           // 后继回头牵住前驱
}

void print() {
    for (int p = head; p != 0; p = nxt[p]) cout << val[p] << ' ';
    cout << '\n';
}

void printReverse() {
    for (int p = tail; p != 0; p = pre[p]) cout << val[p] << ' ';
    cout << '\n';
}
}  // namespace DA

// ================= 五、循环单链表（指针版，不带头节点） =================
namespace C {
struct CNode {
    int val;
    CNode* next;   // 最后一个节点的 next 指回第一个节点
    CNode(int x) : val(x), next(nullptr) {}
};

CNode* build(int n) {   // 建 1..n 的环（尾插法）
    if (n < 1) return nullptr;
    CNode* head = new CNode(1);
    CNode* tail = head;
    for (int i = 2; i <= n; i++) {
        tail->next = new CNode(i);
        tail = tail->next;
    }
    tail->next = head;   // 首尾相连
    return head;
}

bool empty(CNode* head) { return head == nullptr; }

int getLength(CNode* head) {
    if (head == nullptr) return 0;
    int n = 0;
    CNode* p = head;
    do {
        n++;
        p = p->next;
    } while (p != head);   // 走回起点，一圈结束
    return n;
}

void print(CNode* head) {
    if (head == nullptr) return;
    CNode* p = head;
    do {
        cout << p->val << ' ';
        p = p->next;
    } while (p != head);
    cout << '\n';
}

CNode* find(CNode* head, int x) {
    if (head == nullptr) return nullptr;
    CNode* p = head;
    do {
        if (p->val == x) return p;
        p = p->next;
    } while (p != head);
    return nullptr;
}

CNode* getKth(CNode* head, int k) {
    if (k < 1) return nullptr;
    CNode* p = head;
    for (int i = 1; i < k && p != nullptr; i++) p = (p->next == head) ? nullptr : p->next;
    return p;
}

CNode* last(CNode* head) {   // 找最后一个节点：从 head 走到 next 指回 head 的那个
    CNode* t = head;
    while (t->next != head) t = t->next;
    return t;
}

void pushFront(CNode*& head, int x) {
    CNode* p = new CNode(x);
    if (head == nullptr) { p->next = p; head = p; return; }   // 空环：自己指向自己
    CNode* t = last(head);
    p->next = head;
    t->next = p;       // 尾节点要改牵新节点
    head = p;
}

void pushBack(CNode*& head, int x) {   // 尾插 = 头插后把 head 移到新节点的下一个
    pushFront(head, x);
    head = head->next;
}

void insertKth(CNode*& head, int k, int x) {   // 插入后成为第 k 个节点
    if (k < 1 || k > getLength(head) + 1) return;
    if (k == 1) { pushFront(head, x); return; }
    CNode* pre = getKth(head, k - 1);
    CNode* p = new CNode(x);
    p->next = pre->next;   // 和单链表一样：先牵后继，再改前驱
    pre->next = p;
}

void popFront(CNode*& head) {
    if (head == nullptr) return;
    if (head->next == head) { delete head; head = nullptr; return; }   // 只有一个节点
    CNode* t = last(head);
    CNode* p = head;
    t->next = head->next;   // 尾节点改牵新的头
    delete p;
    head = t->next;
}

void popBack(CNode*& head) {
    if (head == nullptr) return;
    if (head->next == head) { delete head; head = nullptr; return; }
    CNode* pre = head;      // pre 是尾节点的前驱
    while (pre->next->next != head) pre = pre->next;
    delete pre->next;
    pre->next = head;       // 新尾指回头节点
}

void eraseKth(CNode*& head, int k) {
    if (k < 1 || k > getLength(head)) return;
    if (k == 1) { popFront(head); return; }
    CNode* pre = getKth(head, k - 1);
    CNode* p = pre->next;
    pre->next = p->next;   // 跨过 p（删最后一个节点时，p->next 正好是 head）
    delete p;
}

void eraseValue(CNode*& head, int x) {   // 删除第一个值为 x 的节点
    if (head == nullptr) return;
    if (head->val == x) { popFront(head); return; }
    CNode* pre = head;
    while (pre->next != head && pre->next->val != x) pre = pre->next;
    if (pre->next == head) return;   // 找了一圈没找到
    CNode* p = pre->next;
    pre->next = p->next;
    delete p;
}

void clear(CNode*& head) {
    if (head == nullptr) return;
    last(head)->next = nullptr;   // 先断开环，再按普通单链表释放
    while (head != nullptr) {
        CNode* p = head;
        head = head->next;
        delete p;
    }
}

int josephus(int n, int k) {   // n 个人围成一圈，从 1 号开始报数，报到 k 的人出列
    if (n < 1) return 0;
    CNode* head = build(n);
    CNode* pre = last(head);            // pre 始终跟在“开始报数的人”前面
    while (pre->next != pre) {          // 环里不止一个人
        for (int i = 1; i < k; i++) pre = pre->next;   // 报数 k-1 次后，pre->next 就是报到 k 的人
        CNode* p = pre->next;
        pre->next = p->next;            // 出列
        delete p;
    }
    int ans = pre->val;
    delete pre;
    return ans;
}
}  // namespace C

// ================= 六、循环双链表（指针版，带哨兵头节点） =================
namespace CD {
struct CDNode {
    int val;
    CDNode* prev;
    CDNode* next;
    CDNode(int x) : val(x), prev(nullptr), next(nullptr) {}
};

CDNode* init() {   // 只需要一个哨兵，空表时它自己指向自己
    CDNode* h = new CDNode(0);
    h->next = h;
    h->prev = h;
    return h;
}

bool empty(CDNode* h) { return h->next == h; }

int size(CDNode* h) {
    int n = 0;
    for (CDNode* p = h->next; p != h; p = p->next) n++;
    return n;
}

void print(CDNode* h) {
    for (CDNode* p = h->next; p != h; p = p->next) cout << p->val << ' ';
    cout << '\n';
}

void printReverse(CDNode* h) {
    for (CDNode* p = h->prev; p != h; p = p->prev) cout << p->val << ' ';
    cout << '\n';
}

CDNode* find(CDNode* h, int x) {
    for (CDNode* p = h->next; p != h; p = p->next)
        if (p->val == x) return p;
    return nullptr;
}

CDNode* getKth(CDNode* h, int k) {
    if (k < 1) return nullptr;
    CDNode* p = h->next;
    for (int i = 1; i < k && p != h; i++) p = p->next;
    return p == h ? nullptr : p;
}

void insertAfter(CDNode* pos, int x) {   // 循环双链表：没有任何特判
    CDNode* p = new CDNode(x);
    p->next = pos->next;       // ① 新节点牵住后继
    p->prev = pos;             // ② 新节点牵住前驱
    pos->next->prev = p;       // ③ 后继回头牵住新节点
    pos->next = p;             // ④ 前驱牵住新节点
}

void pushFront(CDNode* h, int x) { insertAfter(h, x); }            // 在哨兵后面插 = 头插
void pushBack(CDNode* h, int x) { insertAfter(h->prev, x); }       // 在尾节点后面插 = 尾插

void insertBefore(CDNode* pos, int x) { insertAfter(pos->prev, x); }

void insertKth(CDNode* h, int k, int x) {
    if (k < 1 || k > size(h) + 1) return;
    CDNode* pre = (k == 1) ? h : getKth(h, k - 1);
    insertAfter(pre, x);
}

void erase(CDNode* p) {   // 删除已知节点，O(1)，没有任何特判
    p->prev->next = p->next;   // 前驱跨过 p
    p->next->prev = p->prev;   // 后继回头牵住前驱
    delete p;
}

void popFront(CDNode* h) { if (!empty(h)) erase(h->next); }
void popBack(CDNode* h) { if (!empty(h)) erase(h->prev); }

void eraseValue(CDNode* h, int x) {   // 删除第一个值为 x 的节点
    CDNode* p = find(h, x);
    if (p != nullptr) erase(p);
}

void eraseAll(CDNode* h, int x) {
    CDNode* p = h->next;
    while (p != h) {
        CDNode* nxt = p->next;
        if (p->val == x) erase(p);
        p = nxt;
    }
}

void reverse(CDNode* h) {
    for (CDNode* p = h->next; p != h; p = p->prev) swap(p->prev, p->next);
    swap(h->prev, h->next);   // 哨兵也遵守同样的规则
}

void clear(CDNode* h) {
    while (!empty(h)) popFront(h);
}

void destroy(CDNode* h) {
    clear(h);
    delete h;
}
}  // namespace CD

// ================= 自测 =================
vector<int> sToVec(S::Node* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
vector<int> dToVec(const D::DList& L) { vector<int> v; for (D::DNode* p = L.head->next; p; p = p->next) v.push_back(p->val); return v; }
vector<int> dToVecRev(const D::DList& L) { vector<int> v; for (D::DNode* p = L.tail; p != L.head; p = p->prev) v.push_back(p->val); return v; }
vector<int> cToVec(C::CNode* h) {
    vector<int> v;
    if (!h) return v;
    C::CNode* p = h;
    do { v.push_back(p->val); p = p->next; } while (p != h);
    return v;
}
vector<int> cdToVec(CD::CDNode* h) { vector<int> v; for (CD::CDNode* p = h->next; p != h; p = p->next) v.push_back(p->val); return v; }
vector<int> cdToVecRev(CD::CDNode* h) { vector<int> v; for (CD::CDNode* p = h->prev; p != h; p = p->prev) v.push_back(p->val); return v; }

// 检查双链表每个节点的前驱后继是否互相指对（prev->next == 自己 && next->prev == 自己）
void dCheck(const D::DList& L) {
    assert(L.head->next == nullptr || L.head->next->prev == L.head);
    for (D::DNode* p = L.head->next; p != nullptr; p = p->next) assert(p->prev->next == p);
    if (L.head->next == nullptr) assert(L.tail == L.head);
    else assert(L.tail->next == nullptr);
}
void cdCheck(CD::CDNode* h) {
    for (CD::CDNode* p = h->next; p != h; p = p->next) assert(p->prev->next == p && p->next->prev == p);
}

void testS() {
    using namespace S;
    vector<int> a = {1, 2, 3, 4, 5};
    Node* h = buildHead(a);
    assert(sToVec(h) == (vector<int>{5, 4, 3, 2, 1}));
    clear(h);
    assert(h == nullptr);
    h = buildTail(a);
    assert(sToVec(h) == a && getLength(h) == 5);
    assert(find(h, 3)->val == 3 && find(h, 9) == nullptr);
    assert(getKth(h, 1) == h && getKth(h, 5)->val == 5 && getKth(h, 6) == nullptr);

    insertAfter(getKth(h, 2), 99);
    assert(sToVec(h) == (vector<int>{1, 2, 99, 3, 4, 5}));
    insertKth(h, 1, 0);
    insertKth(h, 8, 6);
    insertKth(h, 20, 7);
    insertKth(h, 0, 7);
    assert(sToVec(h) == (vector<int>{0, 1, 2, 99, 3, 4, 5, 6}));
    eraseAfter(getKth(h, 3));
    assert(sToVec(h) == (vector<int>{0, 1, 2, 3, 4, 5, 6}));

    Node* e = nullptr;
    insertKth(e, 1, 7);
    insertKth(e, 2, 8);
    assert(sToVec(e) == (vector<int>{7, 8}));
    insertKth(e, 1, 6);
    assert(sToVec(e) == (vector<int>{6, 7, 8}));
    clear(e);

    clear(h);
    for (int x : {5, 1, 3, 1, 9, 7}) insertSorted(h, x);
    assert(sToVec(h) == (vector<int>{1, 1, 3, 5, 7, 9}));

    popBack(h); popFront(h);
    assert(sToVec(h) == (vector<int>{1, 3, 5, 7}));
    eraseKth(h, 1); eraseKth(h, 3); eraseKth(h, 99); eraseKth(h, 0);
    assert(sToVec(h) == (vector<int>{3, 5}));
    eraseValue(h, 5); eraseValue(h, 3); eraseValue(h, 3);
    assert(h == nullptr);
    popBack(h); popFront(h); eraseValue(h, 1);

    h = buildTail(vector<int>{2, 1, 2, 3, 2, 2, 4, 2});
    eraseValue(h, 2);
    assert(sToVec(h) == (vector<int>{1, 2, 3, 2, 2, 4, 2}));
    eraseValue(h, 2);
    assert(sToVec(h) == (vector<int>{1, 3, 2, 2, 4, 2}));
    eraseAll(h, 2);
    assert(sToVec(h) == (vector<int>{1, 3, 4}));
    eraseAll(h, 9);
    assert(sToVec(h) == (vector<int>{1, 3, 4}));
    eraseAll(h, 1); eraseAll(h, 4);
    assert(sToVec(h) == (vector<int>{3}));
    eraseAll(h, 3);
    assert(h == nullptr);

    h = buildTail(a);
    h = reverse(h);
    assert(sToVec(h) == (vector<int>{5, 4, 3, 2, 1}));
    h = reverseRec(h);
    assert(sToVec(h) == a);
    clear(h);
    h = reverse(h);
    assert(h == nullptr);
    h = reverseRec(h);
    assert(h == nullptr);
    pushFront(h, 1);
    h = reverse(h);
    assert(sToVec(h) == (vector<int>{1}));
    h = reverseRec(h);
    assert(sToVec(h) == (vector<int>{1}));

    assert(middle(h)->val == 1);
    clear(h);
    assert(middle(h) == nullptr && kthFromEnd(h, 1) == nullptr && !hasCycle(h));
    h = buildTail(a);
    assert(middle(h)->val == 3);
    popBack(h);
    assert(middle(h)->val == 3);
    clear(h);
    h = buildTail(a);
    for (int k = 1; k <= 5; k++) assert(kthFromEnd(h, k)->val == 6 - k);
    assert(kthFromEnd(h, 6) == nullptr && kthFromEnd(h, 0) == nullptr);

    assert(getKth(h, 0) == nullptr && getKth(h, -3) == nullptr && getKth(h, 6) == nullptr);
    assert(!hasCycle(h) && cycleStart(h) == nullptr);
    Node* t = h;
    while (t->next) t = t->next;
    t->next = getKth(h, 3);          // 5 -> 3，环从 3 开始
    assert(hasCycle(h) && cycleStart(h) == getKth(h, 3));
    t->next = h;
    assert(hasCycle(h) && cycleStart(h) == h);
    t->next = nullptr;
    clear(h);
    h = nullptr;
    pushBack(h, 1);   // 空表尾插
    insertAfter(h, 9);   // 在尾节点后插入
    assert(sToVec(h) == (vector<int>{1, 9}));
    clear(h);

    Node* x = buildTail(vector<int>{1, 3, 5});
    Node* y = buildTail(vector<int>{2, 3, 4});
    Node* m = merge(x, y);
    assert(sToVec(m) == (vector<int>{1, 2, 3, 3, 4, 5}));
    clear(m);
    x = nullptr; y = buildTail(a);
    m = merge(x, y);
    assert(sToVec(m) == a);
    m = merge(m, x);
    assert(sToVec(m) == a);
    clear(m);
    x = nullptr; y = nullptr;
    assert(merge(x, y) == nullptr);

    h = buildTail(vector<int>{1, 1, 1, 2, 3, 3, 4, 4, 4});
    dedupeSorted(h);
    assert(sToVec(h) == (vector<int>{1, 2, 3, 4}));
    clear(h);
    h = buildTail(vector<int>{7, 7});
    dedupeSorted(h);
    assert(sToVec(h) == (vector<int>{7}));
    clear(h);
    dedupeSorted(h);
    assert(h == nullptr);

    // 文档第 7 章手算题 3
    h = buildTail(vector<int>{1, 2, 3, 4, 5});
    pushBack(h, 6);
    eraseKth(h, 2);
    h = reverse(h);
    assert(sToVec(h) == (vector<int>{6, 5, 4, 3, 1}));
    clear(h);
}

void testA() {
    using namespace A;
    insertHead(1); insertHead(2); insertHead(3);
    assert(head == 3 && tail == 1);
    insertTail(4);
    // 数组版用 cout 输出，这里只检查结构
    assert(val[head] == 3 && val[tail] == 4 && val[getKth(4)] == 4 && getKth(5) == 0);
    insertAfter(head, 30);
    assert(nxt[head] != 0 && val[nxt[head]] == 30 && tail == 4);
    insertAfter(tail, 5);
    assert(val[tail] == 5 && nxt[tail] == 0);
    eraseAfter(getKth(1));   // 删 30
    assert(val[nxt[head]] == 2);
    eraseAfter(getKth(4));   // 删尾 5
    assert(val[tail] == 4 && nxt[tail] == 0);
    eraseValue(3);           // 删头
    assert(val[head] == 2 && val[tail] == 4);
    eraseValue(4);           // 删尾
    assert(val[tail] == 1 && nxt[tail] == 0);
    eraseValue(9);
    vector<int> v;
    for (int p = head; p; p = nxt[p]) v.push_back(val[p]);
    assert(v == (vector<int>{2, 1}));
    reverse();
    v.clear();
    for (int p = head; p; p = nxt[p]) v.push_back(val[p]);
    assert(v == (vector<int>{1, 2}) && val[tail] == 2);
    eraseValue(1); eraseValue(2);
    assert(head == 0 && tail == 0);
    eraseValue(1);
    assert(head == 0 && tail == 0);
    insertHead(9);
    assert(head == tail && head != 0);
}

void testD() {
    using namespace D;
    DList L;
    init(L);
    dCheck(L);
    assert(empty(L) && size(L) == 0 && find(L, 1) == nullptr && getKth(L, 1) == nullptr);
    popFront(L); popBack(L); eraseValue(L, 1); eraseAll(L, 1); eraseKth(L, 1); eraseKth(L, 0); insertKth(L, 5, 1); reverse(L);
    dCheck(L);
    assert(empty(L));

    pushFront(L, 9);   // 空表上头插：tail 必须指向新节点
    dCheck(L);
    assert(size(L) == 1 && L.tail == L.head->next && dToVec(L) == (vector<int>{9}));
    popFront(L);
    dCheck(L);
    assert(empty(L));

    pushBack(L, 2);
    dCheck(L);
    assert(!empty(L) && size(L) == 1 && dToVec(L) == (vector<int>{2}));
    pushFront(L, 1);
    pushBack(L, 3);
    pushFront(L, 0);
    dCheck(L);
    assert(dToVec(L) == (vector<int>{0, 1, 2, 3}));
    assert(dToVecRev(L) == (vector<int>{3, 2, 1, 0}));

    insertAfter(L, getKth(L, 2), 15);
    insertAfter(L, L.head, -1);
    insertAfter(L, L.tail, 4);
    dCheck(L);
    assert(dToVec(L) == (vector<int>{-1, 0, 1, 15, 2, 3, 4}));

    insertBefore(L, getKth(L, 1), -2);
    insertBefore(L, L.tail, 35);
    dCheck(L);
    assert(dToVec(L) == (vector<int>{-2, -1, 0, 1, 15, 2, 3, 35, 4}));

    insertKth(L, 1, -3);
    insertKth(L, 5, 5);
    insertKth(L, size(L) + 1, 5);
    insertKth(L, 99, 5);
    insertKth(L, 0, 5);
    dCheck(L);
    assert(dToVec(L) == (vector<int>{-3, -2, -1, 0, 5, 1, 15, 2, 3, 35, 4, 5}));

    erase(L, getKth(L, 6));      // 中间
    erase(L, L.head->next);      // 头
    erase(L, L.tail);            // 尾
    dCheck(L);
    assert(dToVec(L) == (vector<int>{-2, -1, 0, 5, 15, 2, 3, 35, 4}));
    eraseKth(L, 1); eraseKth(L, size(L)); eraseKth(L, 99);
    assert(dToVec(L) == (vector<int>{-1, 0, 5, 15, 2, 3, 35}));
    eraseValue(L, 35); eraseValue(L, -1); eraseValue(L, 99);
    assert(dToVec(L) == (vector<int>{0, 5, 15, 2, 3}));
    dCheck(L);

    popFront(L); popBack(L);
    assert(dToVec(L) == (vector<int>{5, 15, 2}));

    reverse(L);
    dCheck(L);
    assert(dToVec(L) == (vector<int>{2, 15, 5}) && dToVecRev(L) == (vector<int>{5, 15, 2}));
    reverse(L);
    assert(dToVec(L) == (vector<int>{5, 15, 2}));

    pushBack(L, 2); pushFront(L, 2);
    eraseAll(L, 2);
    dCheck(L);
    assert(dToVec(L) == (vector<int>{5, 15}));
    eraseAll(L, 5); eraseAll(L, 15);
    dCheck(L);
    assert(empty(L) && L.tail == L.head);

    pushBack(L, 1); pushBack(L, 2);
    clear(L);
    dCheck(L);
    assert(empty(L));
    destroy(L);
}

void testDA() {
    using namespace DA;
    erase(1);                     // 空表不能崩（编号 1 的 pre/nxt 都是 0）
    insertTail(1); insertTail(2); insertTail(3);
    assert(head == 1 && tail == 3);
    insertAfter(head, 10);        // 1 10 2 3
    insertAfter(tail, 4);         // 1 10 2 3 4
    assert(val[nxt[head]] == 10 && val[tail] == 4);
    erase(nxt[head]);             // 1 2 3 4
    erase(head);                  // 2 3 4
    erase(tail);                  // 2 3
    vector<int> v;
    for (int p = head; p; p = nxt[p]) v.push_back(val[p]);
    assert(v == (vector<int>{2, 3}));
    v.clear();
    for (int p = tail; p; p = pre[p]) v.push_back(val[p]);
    assert(v == (vector<int>{3, 2}));
    erase(head);                  // 3
    erase(head);
    assert(head == 0 && tail == 0);
}

int josephusFormula(int n, int k) {   // 数学递推，用来对拍
    int f = 0;
    for (int i = 2; i <= n; i++) f = (f + k) % i;
    return f + 1;
}

void testC() {
    using namespace C;
    CNode* h = nullptr;
    assert(empty(h) && getLength(h) == 0 && find(h, 1) == nullptr && getKth(h, 1) == nullptr);
    popFront(h); popBack(h); eraseKth(h, 1); eraseValue(h, 1); insertKth(h, 1, 1); clear(h);
    assert(h == nullptr);

    pushFront(h, 2);
    assert(cToVec(h) == (vector<int>{2}) && h->next == h);
    pushFront(h, 1);
    pushBack(h, 3);
    assert(cToVec(h) == (vector<int>{1, 2, 3}) && last(h)->val == 3 && last(h)->next == h);
    assert(getLength(h) == 3 && find(h, 3)->val == 3 && find(h, 9) == nullptr);
    assert(getKth(h, 1) == h && getKth(h, 3)->val == 3 && getKth(h, 4) == nullptr);

    insertKth(h, 1, 0); insertKth(h, 3, 15); insertKth(h, 6, 4); insertKth(h, 99, 9); insertKth(h, 0, 9);
    assert(cToVec(h) == (vector<int>{0, 1, 15, 2, 3, 4}));

    eraseValue(h, 15); eraseValue(h, 0); eraseValue(h, 4); eraseValue(h, 9);
    assert(cToVec(h) == (vector<int>{1, 2, 3}));
    eraseKth(h, 2); eraseKth(h, 1); eraseKth(h, 99);
    assert(cToVec(h) == (vector<int>{3}));
    eraseKth(h, 1);
    assert(h == nullptr);

    h = build(3);
    popBack(h);
    assert(cToVec(h) == (vector<int>{1, 2}));
    popFront(h);
    assert(cToVec(h) == (vector<int>{2}));
    popFront(h);
    assert(h == nullptr);

    h = build(100);
    eraseKth(h, 100);
    assert(last(h)->next == h && getLength(h) == 99);
    clear(h);
    assert(h == nullptr);

    for (int n = 1; n <= 60; n++)
        for (int k = 1; k <= 7; k++) assert(josephus(n, k) == josephusFormula(n, k));
    assert(josephus(5, 3) == 4 && josephus(6, 2) == 5);
}

void testCD() {
    using namespace CD;
    CDNode* h = init();
    cdCheck(h);
    assert(empty(h) && size(h) == 0 && find(h, 1) == nullptr && getKth(h, 1) == nullptr);
    popFront(h); popBack(h); eraseValue(h, 1); eraseAll(h, 1); insertKth(h, 3, 1); insertKth(h, 0, 1); reverse(h);
    cdCheck(h);
    assert(empty(h));

    pushBack(h, 2);
    cdCheck(h);
    assert(!empty(h) && size(h) == 1 && cdToVec(h) == (vector<int>{2}));
    pushFront(h, 1);
    pushBack(h, 3);
    pushFront(h, 0);
    cdCheck(h);
    assert(cdToVec(h) == (vector<int>{0, 1, 2, 3}));
    assert(cdToVecRev(h) == (vector<int>{3, 2, 1, 0}));

    insertAfter(h, 10);                 // 头插
    insertAfter(h->prev, 40);           // 尾插
    insertAfter(getKth(h, 3), 15);
    insertBefore(h->next, -10);
    insertBefore(h->prev, 35);
    insertKth(h, 1, -20); insertKth(h, 4, 12); insertKth(h, size(h) + 1, 50);
    insertKth(h, 99, 9); insertKth(h, 0, 9);
    cdCheck(h);
    assert(cdToVec(h) == (vector<int>{-20, -10, 10, 12, 0, 1, 15, 2, 3, 35, 40, 50}));

    erase(h->next); erase(h->prev);
    erase(getKth(h, 1)); erase(getKth(h, size(h)));
    cdCheck(h);
    assert(cdToVec(h) == (vector<int>{10, 12, 0, 1, 15, 2, 3, 35}));
    eraseValue(h, 15); eraseValue(h, 0); eraseValue(h, 35); eraseValue(h, 9);
    assert(cdToVec(h) == (vector<int>{10, 12, 1, 2, 3}));

    reverse(h);
    cdCheck(h);
    assert(cdToVec(h) == (vector<int>{3, 2, 1, 12, 10}) && cdToVecRev(h) == (vector<int>{10, 12, 1, 2, 3}));
    reverse(h);
    assert(cdToVec(h) == (vector<int>{10, 12, 1, 2, 3}));

    popFront(h); popBack(h);
    assert(cdToVec(h) == (vector<int>{12, 1, 2}));
    pushFront(h, 2); pushBack(h, 2);
    eraseAll(h, 2);
    cdCheck(h);
    assert(cdToVec(h) == (vector<int>{12, 1}));
    eraseAll(h, 12); eraseAll(h, 1);
    cdCheck(h);
    assert(empty(h) && h->next == h && h->prev == h);

    pushBack(h, 1); pushBack(h, 2);
    clear(h);
    assert(empty(h));
    destroy(h);
}

int main() {
    testS();
    testA();
    testD();
    testDA();
    testC();
    testCD();
    cout << "全部自测通过\n";
    return 0;
}
