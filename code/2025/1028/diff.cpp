#include <bits/stdc++.h>
using namespace std;
int main()
{
for(int i=1;;i++)
{
    cout<<"No. "<<i<<'\n';
    // 把数据生成器生成的数据写入 box.in
    system("./gen > box.in");
    // 把 box.in 的内容交给 box 运行，输出到 box.ans
    system("./box < box.in > box.ans"); 
    // 把 box.in 的内容交给 brute-force 运行，输出到 box(bf).ans
    system("./brute-force < box.in > box(bf).ans");
    // 比较 box.ans 与 box(bf).ans，若不同则获得了一组错误样例
    if(system("diff box.ans box(bf).ans")!=0)
    {
        cout<<"GG"<<'\n';
        break;
    }
}
}

