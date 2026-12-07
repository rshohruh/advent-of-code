#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    vector<vector<int>> g(2027);

    while(cin >> s) {
        for(char &c : s) {
            if(c == '-' || c == ',') c = ' ';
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

    for(int i = 0; i < g.size(); ++i) {
        if(g[i].size() == 2) {
            q.push(i);
            d[i] = 0;
        }
    }

    while(!q.empty()) {
        int u = q.front(); q.pop();

        for(int v : g[u]) {
            if(d[v] == -1) {
                d[v] = d[u] + 1;
                q.push(v);
            }
        }
    }

    cout << max_element(d.begin(), d.end()) - d.begin() << endl;

    return 0;
}