#include <bits/stdc++.h>
using namespace std;
string a[100005];
int n;
bool cmp(string s1, string s2) { return s1 + s2 < s2 + s1; }
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    sort(a + 1, a + n + 1, cmp);

    for (int i = 1; i <= n; i++)
        cout << a[i];
    return 0;
}
