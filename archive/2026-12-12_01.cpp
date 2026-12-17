#include <bits/stdc++.h>
using namespace std;

const int MAXN = 105;
int a[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, x;
    cin >> n >> k >> x;

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> a[i][j];

    int shift[MAXN] = {0};
    int cnt = 0;
    for (int j = 1; j < n; j += 2)
        shift[j] = cnt++ % k + 1;

    for (int i = 0; i < n; ++i) {
        int sum = 0;
        for (int j = 0; j < n; ++j) {
            int s = shift[j];
            if (s == 0)      sum += a[i][j];
            else if (i < s)  sum += x;
            else             sum += a[i - s][j];
        }
        if (i) cout << ' ';
        cout << sum;
    }
    cout << '\n';

    return 0;
}