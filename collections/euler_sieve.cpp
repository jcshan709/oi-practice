/*
    线性筛，亦称欧拉筛
    可以在线性时间内求出 1~N 之间的所有素数
*/

#include <vector>
#include <concepts>
#include <numbers>
#include <cmath>
#include <stdexcept>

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

// 封装进 class 的版本
// 要求 C++20 及以上
namespace sealed {
    template<std::unsigned_integral T>
    class euler_sieve {
    private:
        size_t n;
        std::vector<T> prime;
        std::vector<bool> not_prime;
    protected:
        void sieve() {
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
    public:
        using iterator = typename std::vector<T>::const_iterator;
        // 1~n 里的素数个数不会超过该估计值
        // 参考 https://zhuanlan.zhihu.com/p/509771255
        static inline size_t estimate(size_t n) {
            constexpr double beta = (4*std::numbers::ln2/std::numbers::ln10 + 1./3);
            return beta * n / log10(n);
        }
        // 初始化并开始计算
        euler_sieve(size_t n): n{n} {
            prime.reserve(estimate(n));
            not_prime.resize(n+1, 0);
            this->sieve();
        }
        // 判断 x 是否为素数
        // x 必须小于 n
        bool operator()(T x) const {
            [[likely]]
            if (x <= n) return !not_prime[x];
            throw std::out_of_range{""};
        }
        // 获取第 x 个素数
        // 第 x 个素数必须在这个范围内
        T operator[](size_t x) const {
            [[likely]]
            if (x <= prime.size()) return prime[x];
            throw std::out_of_range{""};
        }
        iterator begin() const {
            return this->prime.cbegin();
        }
        iterator end() const {
            return this->prime.cend();
        }
    };
}
