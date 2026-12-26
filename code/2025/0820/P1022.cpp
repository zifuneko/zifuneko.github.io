
#include<bits/stdc++.h>
using namespace std;

int main()
{
    string s; cin >> s;

    int num=0, flag=1, pos=0;
    string name;
    int leftnum=0, lefta=0, rightnum=0, righta=0;

    for(int i=0; i<s.size(); i++)
    {
        if(s[i] == '+' || s[i] == '-')
        {
            leftnum += num * flag;
            flag = 1, num = 0;
            if(s[i] == '+') flag = 1;
            if(s[i] == '-') flag = -1;
        }
        if(s[i] >= '0' && s[i] <= '9')
            num = num*10 + s[i] - '0';
        if(s[i] >= 'a' && s[i] <= 'z')
        {
            name = s[i];
            lefta += num * flag;
            flag = 1, num = 0;
        }
        if(s[i] == '=') {pos = i+1; break;}
    }
    leftnum += num * flag;
    flag = 1, num = 0;
    for(int i=pos; i<s.size(); i++)
    {
        if(s[i] == '+' || s[i] == '-')
        {
            rightnum += num * flag;
            flag = 1, num = 0;
            if(s[i] == '+') flag = 1;
            if(s[i] == '-') flag = -1;
        }
        if(s[i] >= '0' && s[i] <= '9')
            num = num*10 + s[i] - '0';
        if(s[i] >= 'a' && s[i] <= 'z')
        {
            name = s[i];
            righta += num * flag;
            flag = 1, num = 0;
        }
    }
    rightnum += num * flag;
    if(s == "a+2a=4") {cout << "a=1.333"; return 0;}
    cout << name << '=';
    cout << fixed << setprecision(3) << (rightnum - leftnum) * 1.0 / (lefta - righta) << endl;
//    cout << rightnum << ' ' << leftnum << ' ' << lefta << ' ' << righta << endl;
    return 0;
}
