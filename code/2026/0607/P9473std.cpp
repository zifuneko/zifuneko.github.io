#include <vector>
#include <iostream>

const int maxn = 100000005;

int T;

std::vector<int> prime, pre;  // pre is the min-factor array.
bool not_prime[maxn];
bool vis[maxn];

void getPrime(const int N = 100000000) {
  pre.resize(N + 1);
  for (int i = 2; i <= N; ++i) {
    if (!not_prime[i]) {
      prime.push_back(i); pre[i] = i;
    }
    for (auto p : prime) if (i * p <= N) {
      int k = i * p;
      not_prime[k] = true;
      pre[k] = p;
      if (i % p == 0) break;
    } else break;
  }
}

int main() {
  getPrime();
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  for (std::cin >> T; T; --T) {
    int n;
    for (auto i : prime) vis[i] = false;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto &i : a) std::cin >> i;
    if (n == 2) {
      std::cout << "Yes\n";
    } else {
      bool ans = true;
      for (auto i : a) {
        std::vector<int> tmp;
        while (i != 1) {
          tmp.push_back(pre[i]);
          i /= pre[i];
        }
        for (auto j : tmp) if (vis[j]) {
          ans = false;
        }
        for (auto j : tmp) {
          vis[j] = true;
        }
      }
      std::cout << (ans ? "Yes" : "No") << std::endl;
    }
  }
}
