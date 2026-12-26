#include<bits/stdc++.h>
using namespace std;

// https://blog.csdn.net/m0_74447750/article/details/147538821
signed main()
{
    // 构造
    vector<int> v1; // 默认构造
    vector<int> v2(100); // 指定大小（默认值初始化）
    vector<int> v3(100, 1); // 指定大小和值
    vector<int> v4(v3); // 拷贝构造
    // 后面三种构造方法相当于一个数组，其中已经有了100个元素，若再加入元素(push_back())会加到第101个位置上
    for(auto t : v4) cout << t << ' '; // 100个1
    cout << endl;
    
    // 访问 O(1)
    for(int i=1; i<=10; i++) v1.push_back(i);
    cout << v1[0] << endl; // 下标访问，无边界检查，会段错误。
    cout << v1.at(1) << endl; // 带边界检查，若无该元素抛出 std::out_of_range
    cout << v1.front() << endl; // 访问首元素
    cout << v1.back() << endl; // 访问尾元素
    
    // 添加
    v1.push_back(1); // 尾部添加 O(1)
    v1.insert(v1.begin()+5, 1); // 指定位置插入 O(n)
    v1.insert(v1.begin()+6, 10, 100); // 插入 10 个 100 O(n+k)
    for(auto t : v1) cout << t << ' ';

    // 删除
    v1.pop_back(); // 删除尾部 O(1)
    v1.erase(v1.begin() + 5); // 删除指定位置 O(n)
    v1.erase(v1.begin() + 2, v1.begin() + 5); // 删除范围 O(n+k)
    for(auto t : v1) cout << t << ' ';
    v1.clear(); // 清空所有元素 O(n)
    cout << endl;

    // 其他
    cout << v1.size() << ' '; // 大小
    cout << v1.empty() << endl; // 是否为空


      
    deque<int> d1;
    queue<int> q1;
    stack<int> s1;

    // stack
    s1.push(1); // 入栈
    s1.top(); // 访问栈顶
    s1.pop(); // 出栈（无返回值）
    s1.size(); // 元素数量
    s1.empty(); // 是否为空

    // queue
    s1.push(1); // 入队
    q1.pop() // 出队
    q1.front() // 访问队首
    q1.back() // 访问队尾
    q1.size() // 元素数量
    q1.empty() // 是否为空


    return 0;
}