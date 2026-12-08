#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    map<string, pair<int, int>> cord;
    map<string, pair<string, string>> between;
    map<string, vector<pair<pair<int, int>, string>>> behind;

    while(cin >> s) {
        string from = s;
        cin >> s >> s;

        if(s == "at") {
            int a, b;
            char c;
            cin >> a >> c >> b;
            cord[from] = {a, b};
        } else if(s == "between") {
            string a, b, c;
            cin >> a >> c >> b;
            between[from] = {a, b};
        } else {
            int a = stoi(s.substr(0, s.find(',')));
            int b = stoi(s.substr(s.find(',') + 1));
            cin >> s >> s;

            behind[from].push_back({{a, b}, s});
            behind[s].push_back({{-a, -b}, from});
        }
    }

    set<string> vis;

    auto rec = [&](auto&& rec, const string& name, pair<int, int>& result) -> bool {
        if(cord.count(name)) {
            result = cord[name];
            return true;
        }
        if(vis.count(name)) return false;
        vis.insert(name);

        if(between.count(name)) {
            pair<int, int> p1, p2;
            auto [first, second] = between[name];

            if(rec(rec, first, p1) && rec(rec, second, p2)) {
                result = cord[name] = {
                    (p1.first + p2.first) / 2,
                    (p1.second + p2.second) / 2
                };
                vis.erase(name);
                return true;
            }
        }

        for(auto [offset, other] : behind[name]) {
            pair<int, int> p;
            if(rec(rec, other, p)) {
                result = cord[name] = {
                    p.first + offset.first,
                    p.second + offset.second
                };
                vis.erase(name);
                return true;
            }
        }

        vis.erase(name);
        return false;
    };

    pair<int, int> ans;
    rec(rec, "X", ans);
    cout << ans.first << "," << ans.second << '\n';
}