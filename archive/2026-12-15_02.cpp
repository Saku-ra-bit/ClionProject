#include<bits/stdc++.h>
using namespace std;


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> num;
    int tem;

    cin>>tem;
    num.push_back(tem);
    char input=0;
    cin>>input;
    for (;input!='=';cin>>input) {
        int temp=0;
        cin>>temp;
        num.push_back(temp);

        if(isalpha(input)){
            continue;
        }
        else if(input=='+'){
            tem+=temp;
        }
        else if(input=='-'){
            tem-=temp;
        }
        else if(input=='*'){
            tem*=temp;
        }
        else if(input=='/') {
            if(temp==0){
                cout<<"ERROR";
                return 0;
            }
            else{
                tem/=temp;
            }
        }
        else{
            cout<<"ERROR";
            return 0;
        }
    }
    cout<<tem;
    return 0;
}
