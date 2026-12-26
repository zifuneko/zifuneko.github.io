#include<bits/stdc++.h>
using namespace std;
int main(){
    string s;
    getline(cin,s);
    int i=s.size()+1;
    for(int j=i-1;j>=1;j--){
        if(s[j][0]>='0'&&s[j][0]<='9'){
            int l=s[j].size();
            for(int k=l-1;k>=0;k--){
                cout<<char(s[j][k]);
            }
        }
        else if(s[j][0]>='a'&&s[j][0]<='z'){
            int l=s[j].size();
            for(int k=0;k<l;k++){
                cout<<char(s[j][k]-'a'+'A');
            }
        }
        else if(s[j][0]>='A'&& s[j][0]<='Z'){
            int l=s[j].size();
            for(int k=0;k<l;k++){
               cout<<char(s[j][k]-'A'+'a'); 
            }
        }
            cout<<' ';
    }
    return 0;
}
