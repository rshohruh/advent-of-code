#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    vector<vector<int>> g(2027);

    while(cin >> s) {
        for(char &c : s) {
            if(c == '-' || c == ',') {
                c = ' ';
            }
        }

        stringstream ss(s);

        int u, v;
        ss >> u;

        while(ss >> v) {
            g[u].push_back(v);
            g[v].push_back(u);
        }
    }

    vector<int> d(2027, -1);
    queue<int> q;

    q.push(2026);
    d[2026] = 0;

    while(!q.empty()) {
        int u = q.front(); q.pop();

        for(int v : g[u]) {
            if(d[v] == -1) {
                d[v] = d[u] + 1;
                q.push(v);
            }
        }
    }

    for(int x = -100; x <= 100; ++x) {
        for(int y = -100; y <= 100; ++y) {
            if(abs(x - 47) + abs(y - 30) == d[1] && abs(x - 29) + abs(y - 59) == d[2] && abs(x - 56) + abs(y - 35) == d[3]) {
                cout << x << "," << y << endl;
            }
        }
    }

    return 0;
}