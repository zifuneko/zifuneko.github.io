
#include <bits/stdc++.h>
using namespace std;

char sw[6];
char s1[6];
int main()
{
    for(int i=10; i<=50; i++)
    {
        cout << "No. " << i << endl;
        // 把数据生成器生成的数据写入 qwq.in(输入数据)
        system("./gen > qwq.in");
        // 把 qwq.in 的内容交给 code(正解) 运行，输出到 code.out
        system("./code < qwq.in > code.out");
        // 把 qwq.in 的内容交给 bl(暴力) 运行，输出到 code.ans
        system("./bl < qwq.in > code.ans");
        // 比较 code.out 与 code.ans，若不同则获得了一组错误样例
        if(system("diff code.out code.ans") != 0)
            {cout << "GG" << endl; break;}
    }
}
        sw[0] = i/10 + '0';
        sw[1] = i%10 + '0';
        sw[2] = '.';
        sw[3] = 'i';
        sw[4] = 'n';
        s1[0] = i/10 + '0';
        s1[1] = i%10 + '0';
        s1[2] = '.';
        s1[3] = 'o';
        s1[4] = 'u';
        s1[5] = 't';