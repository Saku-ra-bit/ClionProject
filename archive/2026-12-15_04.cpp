#include<bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;
    T*=2;
    while(T--){
        string res;
        cin>>res;
        cin.ignore();
        if(res=="lose"){
            for(int i=0;i<5;i++){
                string line;
                getline(cin,line);
            }
        }
        else{
            double V_max=0;
            string Mvp;
            for(int i=0;i<5;i++){
                string ID;
                double Dps=0,M=0,Tow=0,S=0,K=0,D=0,A=0;
                cin>>ID>>Dps>>M>>Tow>>S>>K>>D>>A;
                double V=Dps/50000 + M / 30000 + Tow / 10000 + S / 100 + (K + A) / (D+1);
                if (V>V_max) {
                    V_max=V;
                    Mvp=ID;
                }
            }
            cout<<Mvp<<'\n';
        }
    }
    return 0;
}