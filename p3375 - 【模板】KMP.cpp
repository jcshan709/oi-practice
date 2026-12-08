// https://www.luogu.com.cn/problem/P3375

#include <cstring>
#include <iostream>
#include <vector>
using namespace std;

constexpr int N = 1e6 + 3;

char s1[N], s2[N];
int nx[N];

void build_next(char* s) {
    int pre = nx[0] = 0;
    for (int i = 1; s[i]; i++) {
        if (s[i] == s[pre])
            nx[i] = ++pre;
        else if (!pre)
            nx[i] = 0;
        else pre = nx[pre-1], i--;
    }
}

int kmp(char* x, char* y) {
    build_next(y);
    int i = 0, j = 0;
    while (x[i] && y[j]) {
        if (x[i] == y[j]) i++, j++;
        else if (!j) i++;
        else j = nx[j-1];
    }
    return y[j] ? -1 : i - j;
}

vector<int> kmp_all(char* x, char* y) {
    vector<int> ans;
    if (!*y) {
        for (int i = 0; x[i]; i++)
            ans.push_back(i);
        return ans;
    }
    build_next(y);
    int i = 0, j = 0;
    while (x[i]) {
        if (x[i] == y[j]) {
            i++, j++;
            if (!y[j]) {
                ans.push_back(i - j);
                j = nx[j-1];
            }
        }
        else if (!j) i++;
        else j = nx[j-1];
    }
    return ans;
}

int main() {
    cin.getline(s1, N).getline(s2, N);
    s1[strcspn(s1, "\r\n")] = 0;
    s2[strcspn(s2, "\r\n")] = 0;
    for (auto i : kmp_all(s1, s2))
        cout << i+1 << '\n';
    for (int i = 0; s2[i]; i++)
        cout << nx[i] << ' ';
    return 0;
}
