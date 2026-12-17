#include<bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin>>t;
    while (t--) {
        string s;
        cin>>s;

        bool can_minus_2=false;
        bool can_plus_2=false;

        for (size_t i=1; i+1<s.size(); i++) {
            if (s[i-1]==s[i+1]) {
                if (s[i]!=s[i+1]) {
                    can_minus_2=true;
                }else{
                    can_plus_2=true;
                }
            }
        }

        const int ans=1+(can_minus_2?1:0)+(can_plus_2?1:0);
        cout<<ans<<'\n';
    }
    return 0;
}