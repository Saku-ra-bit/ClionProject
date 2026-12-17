#include<bits/stdc++.h>
using namespace std;

int is_su(int N) {
    int flag=0;
    for (int i=2;i*i<=N;i++) {
        if (N%i==0) {
            flag=1;
            break;
        }
    }
    if (flag==0) {
        return 1;
    }
    else {
        return 0;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin>>N;
    for (int i=2;i*2<=N;i++) {
        if (is_su(i)) {
            int sec=N-i;
            if (is_su(sec)) {
                cout<<N<<" = "<<i<<" + "<<sec;
                return 0;
            }
        }
    }
    return 0;
}