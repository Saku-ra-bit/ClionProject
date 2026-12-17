#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const string line[5][10] = {
        {" - ","   "," - "," - ","   "," - "," - "," - "," - "," - "}, // 顶部横
        {"| |","  |","  |","  |","| |","|  ","|  ","  |","| |","| |"}, // 上半竖
        {"   ","   "," - "," - "," - "," - "," - ","   "," - "," - "}, // 中间横
        {"| |","  |","|  ","  |","  |","  |","| |","  |","| |","  |"}, // 下半竖
        {" - ","   "," - "," - ","   "," - "," - ","   "," - "," - "}  // 底部横
    };

    string s;
    cin >> s;

    for(int i = 0; i < 5; i++){
        for(int j = 0; j < (int)s.size(); j++){
            cout << line[i][s[j] - '0'];
        }
        cout << '\n';
    }
    return 0;
}