#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;
    int total=1,one=1,two=0,mature=0;
    int month=1;
    while(total<T){
        month++;
        int temp=one;
        mature+=two;
        one=mature;
        two=temp;
        total+=mature;
    }
    cout<<month;
    return 0;
}