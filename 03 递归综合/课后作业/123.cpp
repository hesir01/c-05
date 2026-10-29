#include <iostream>
using namespace std;
int main() {
    int a[] = {2, -5, 7, 0, -1};
    int n = sizeof(a) / sizeof(a[0]);
    for (int num : a) {
        if (num > 0) {
            num = 0;
        }
    }

    for (int i = 0; i < n; i++) {
        cout << a[i] << endl;
    }

    return 0;
}
