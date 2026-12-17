#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    int a,b;
    for (int i=0;i<t;i++) {
        cin>>a>>b;
        if (a<=b) {
            cout<<"-1"<<endl;
            continue;
        }
        else if (a>=2*b) {
            cout<<b<<endl;
        }
        else {
            cout<<a-b<<endl;
        }
    }
     return 0;
}