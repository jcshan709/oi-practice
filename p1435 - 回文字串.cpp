// https://www.luogu.com.cn/problem/P1435

#include <algorithm>
#include <cstring>
#include <iostream>
#include <string>
using namespace std;

constexpr int N = 1003;
string s1, s2;
int f[N][N];

int main() {
    getline(cin, s1);
    s1[strcspn(s1.c_str(), "\r\n")] = 0;
    s2.resize(s1.size());
    reverse_copy(s1.cbegin(), s1.cend(), s2.begin());
    for (int i = 1; i <= s1.size(); i++) {
        for (int j = 1; j <= s1.size(); j++) {
            if (s1[i-1] == s2[j-1])
                f[i][j] = f[i-1][j-1] + 1;
            else f[i][j] = max(f[i-1][j], f[i][j-1]);
        }
    }
    cout << s1.size() - f[s1.size()][s2.size()] << endl;
    return 0;
}
