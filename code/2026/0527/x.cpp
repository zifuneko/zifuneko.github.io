#include<bits/stdc++.h>
using namespace std;
int n,m,s[10000001],k;
int main(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>s[i];
    for(int i=1;i<=m;i++){
        cin>>k;
        auto x=lower_bound(s+1,s+1+n,k);
        cout<<lower_bound(s + 1, s + 1 + n, k) - s<<' ';
    }
    cout << fixed<< setprecis
    return 0;
}


先把操作真正“抽象”出来。

设当前哪些位置有兔子，用一个二进制串表示。
一次选择 (K) 的操作，本质上是：

* 对于每个 (i\le n-K)，如果 (i) 有兔子，那么 (i+K) 也会变成有兔子。
* 原来的兔子不会消失。

所以一次操作其实就是：

[
S \leftarrow S \cup (S+K)
]

其中 (S+K={x+K\mid x\in S,x+K<n})。

---

关键观察：

# 1. 有兔子的位置永远不会减少

因此最终能到达的位置，一定都是由最初那些 (1) “传播”出来的。

并且：

> 如果最左边的 (1) 在位置 (p)，那么 (0\sim p-1) 永远不可能出现兔子。

因为操作只能向右传播。

所以：

* 若第一个字符不是 `1`
* 直接输出 `-1`

这是必要条件。

---

# 2. 一次操作能“填满”一个长度为 (K) 的空洞

假设：

```text
1 0 0 0 0
```

选择 (K=1)：

```text
1 1 0 0 0
```

再选 (K=2)：

```text
1 1 1 1 0
```

本质上：

* 只要位置 (i) 已经有兔子
* 选择 (K)
* 就能让 (i+K) 有兔子

于是问题变成：

---

# 3. 状态压缩 BFS

因为：

[
b\le 40
]

可以直接用 `unsigned long long` 存状态。

状态数其实不大，因为可达状态远少于 (2^{40})。

---

## 状态转移

设当前状态是 `s`。

枚举：

[
K=1\sim n-1
]

转移：

```cpp
t = s | (s << K)
```

但高于 (n) 位的部分要截掉。

如果：

```cpp
t != s
```

说明这次操作有新增兔子。

BFS 到全 1 即可。

---

# 为什么 BFS 是对的

每条边代价都是 1（一次搬迁）。

求最少操作次数：

* 无权图最短路
* BFS 正确。

---

# 复杂度

每个状态枚举 (n) 个 (K)。

实际状态数量很少（比赛解法也是 BFS/搜索）。

可以通过。

---

# 代码

```cpp
#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();

    // 最左边必须已经有兔子
    if (s[0] == '0') {
        cout << -1 << '\n';
        return 0;
    }

    ull st = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] == '1')
            st |= (1ULL << i);
    }

    ull FULL;

    if (n == 64) FULL = ~0ULL;
    else FULL = (1ULL << n) - 1;

    queue<ull> q;
    unordered_map<ull,int> dist;

    dist[st] = 0;
    q.push(st);

    while (!q.empty()) {
        ull u = q.front();
        q.pop();

        int d = dist[u];

        if (u == FULL) {
            cout << d << '\n';
            return 0;
        }

        for (int k = 1; k < n; k++) {

            ull v = u | ((u << k) & FULL);

            if (v == u) continue;

            if (!dist.count(v)) {
                dist[v] = d + 1;
                q.push(v);
            }
        }
    }

    cout << -1 << '\n';
}
```

这题最难的地方其实是：

> 意识到“兔子不会减少”，所以整个过程是一个单调扩张的可达性问题。

之后状态压缩 BFS 就很自然了。
