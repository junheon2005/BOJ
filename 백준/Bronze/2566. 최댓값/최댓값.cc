#include <iostream>
using namespace std;

int main() {
    int a, m = 0, mi, mj;
    for (int i = 1; i <= 9; i++) {
        for (int j = 1; j <= 9; j++) {
            cin >> a;
            if (a > m) {
                m = a;
                mi = i;
                mj = j;
            }
        }
    }
    if (m == 0) cout << 0 << "\n" << 1 << " " << 1;
    else cout << m << "\n" << mi << " " << mj;
}