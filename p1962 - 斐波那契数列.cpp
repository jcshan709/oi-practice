#include <concepts>
#include <iostream>
#include <format>
using namespace std;

unsigned long long n;

template<class T>
T qpow(T x, unsigned long long exp)
requires requires(T x) {
    x * x;
    {x * x} -> std::same_as<T>;
} {
    T ans{}, e{exp};
    while (exp) {
        if (exp & 1) ans *= exp;
        e *= e;
        exp >>= 1;
    }
    return ans;
}

template<const unsigned x, const unsigned y, class T>
class matrix {
private:
    array<array<T, x>, y> data;
public:
    array<T, x>& operator[](size_t idx) {
        return data[idx];
    }
    const array<T, x>& operator[](size_t idx) const {
        return data[idx];
    }
};

template<const unsigned dim, class T>
using square_matrix = matrix<dim, dim, T>;

template<const unsigned dim, class T>
auto unit_matrix() -> square_matrix<dim, T> {
    square_matrix<dim, T> res{};
    for (int i = 0; i < dim; i++)
        res[i][i] = 1;
    return res;
}

template<const unsigned x, const unsigned y, class T, const unsigned m>
auto operator*(const matrix<x, m, T>& l, const matrix<m, y, T>& r) {
    matrix<x, y, T> ans{};
    for (unsigned i = 0; i < x; i++) {
        for (unsigned j = 0; j < y; j++) {
            ans[i][j] = 0;
            for (unsigned k = 0; k < m; k++) {
                ans[i][j] += l[i][k] * r[k][j];
            }
        }
    }
    return ans;
}

template<const unsigned dim, class T>
auto matrix_quick_pow(const square_matrix<dim, T>& mat, unsigned exp) {
    square_matrix<dim, T> e = mat;
    auto ans = unit_matrix<dim, T>();
    while (exp) {
        if (exp&1) ans = ans * e;
        e = e * e, exp >>= 1;
    }
    return ans;
}

int main() {
    matrix<2, 2, unsigned long long> A;
    A[0][1] = A[1][0] = A[1][1] = 1;
    A[0][0] = 0;
    auto B = matrix_quick_pow(A, 10);
    for (int i = 0; i < 2; i++)
        cout << format("{} {}\n", B[i][0], B[i][1]);
    return 0;
}
