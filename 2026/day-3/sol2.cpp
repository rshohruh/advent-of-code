#include <iostream>
using namespace std;
int main() {
    vector<string> grid;
    string s;
    while(cin >> s) {
        grid.push_back(s);
    }
    int tot = 0;
    int n = s.size(), m = grid[0].size();

    auto check = [&](int i, int j, int a, int b) {
        for(int k = 0; k < 4; ++k) {
            if(i < 0 || i >= n || j < 0 || j >= m) return false;
            if(grid[i][j] != '#') return false;
            i += a;
            j += b;
            a = -a;
            swap(a, b);
        }
        return true;
    };

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            for (int k = 1; k < max(n, m); ++k) {
                for (int t = 0; t < max(n, m); ++t) {
                    tot += check(i, j, k, t);
                }
            }
        }
    }
    cout << tot << endl;
}