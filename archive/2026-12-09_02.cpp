#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullprt);
    int t;
    cin>>t;
    while (t--) {
        int n;
        cin>>n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin>>a[i];
        }
        int max=0;
        for (int i = 0; i < n; i++) {
            int count=0;
            for (int j = 0; j < n; j++) {
                if (a[j]%a[i]==0) {
                    count++;
                }
            }
            if (count>max) {
                max=count;
            }
        }
        cout<<n-max<<'\n';
    }
    return 0;
}