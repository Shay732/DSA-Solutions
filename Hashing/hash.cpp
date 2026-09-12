#include<iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main(){
    //int hash[256]={0};
    unordered_map<char, int> m;
    string s;
    cin>>s;
    for(int i=0; i<s.size(); i++){
        m[s[i]]++;
    }
    int q;
    cin>>q; 
    while(q--){
        char c;
        cin>>c;
        cout<<m[c]<< endl;
    }

    
    return 0;
}