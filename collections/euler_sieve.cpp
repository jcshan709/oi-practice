/*
    线性筛，亦称欧拉筛
    可以在线性时间内求出 1~N 之间的所有素数
*/

#include <vector>

constexpr int N = 1e6;
bool not_prime[N];
std::vector<int> prime;

void sieve(int n) {
    not_prime[0] = not_prime[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!not_prime[i]) prime.push_back(i);
        for (auto j : prime) {
            if (i * j > n) break;
            not_prime[i*j] = 1;
            if (i % j == 0) break;
        }
    }
}
