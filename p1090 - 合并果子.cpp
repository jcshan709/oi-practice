// https://www.luogu.com.cn/problem/P1090

#include <iostream>
#include <queue>

using namespace std;

priority_queue<int, vector<int>, greater<int>> weight;
int n, sum = 0;

int main() {
    cin >> n;
    while (n--) {
        int x;
        cin >> x;
        weight.push(std::move(x));
    }
    while (weight.size() >= 2) {
        int x = weight.top();
        weight.pop();
        int y = weight.top();
        weight.pop();
        int&& pile = x + y;
        sum += pile;
        weight.push(pile);
    }
    return cout << sum << endl, 0;
}
