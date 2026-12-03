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
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            for(int k = 1; i + k < n && j + k < m; ++k) {
                if(grid[i][j] == '#' && grid[i][j + k] == '#' && grid[i + k][j] == '#' && grid[i + k][j + k] == '#') {
                    tot ++;
                }
            }
        }
    }
    cout << tot << endl;
}