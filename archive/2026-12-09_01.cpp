#include<bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    while (n--) {
        int m;
        cin>>m;
        if (m<4) {
            cout<<"-1"<<'\n';
            continue;
        }
        else {
            cout<<"4 3 2 1 ";
            while (m-4) {
                cout<<' '<<m;
                m--;
            }
            cout<<'\n';
        }
    }
    return 0;
}