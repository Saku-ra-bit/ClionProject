#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin>>s;
    string stop=".";
    int flag=0,cnt=0,n=0;
    int i=0;
    string num;
    while(cin>>num){
        ++i;
        if(num==stop)
        {
            break;
        }
        if(num.find(s)==3){
            if(!flag){
                n=i;
                flag=1;
            }
            cnt++;
        }
    }
    cout<<i-1<<'\n'<<n<<' '<<cnt;
}