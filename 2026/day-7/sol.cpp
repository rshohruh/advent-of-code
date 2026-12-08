#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    map<string, pair<int, int>> cord;
    
    map<string, pair<string, string>> between;
    map<string, pair<pair<int, int>, string>> behind;
    while(cin >> s) {
        string from = s;
        cin >> s >> s;
        if(s == "at") {
            int a, b;
            char c;
            cin >> a >> c >> b;
            cord[from] = {a, b};
            // cout << from << " " << a << " " << b << endl;
        } else if(s == "between") {
            string a, b;
            string c;
            cin >> a >> c >> b;
            between[from] = {a, b};
            // cout << from << " " << a << " " << b << endl;
        } else {
            int a = stoi(s.substr(0, s.find(',')));
            int b = stoi(s.substr(s.find(',') + 1));
            cin >> s >> s;
            behind[from] = {{a, b}, s};
            // cout << from << " " << a << " " << b << " " << s << endl;
        }
    }

    // cout << s << endl;

    auto rec = [&](auto &&rec, string s) -> pair<int, int> {
        if(cord.count(s)) return cord[s];
        else if(between.count(s)) {
            auto [x1, y1] = rec(rec, between[s].first);
            auto [x2, y2] = rec(rec, between[s].second);
            return cord[s] = {(x1 + x2) / 2, (y1 + y2) / 2};
        } else {
            auto [x1, y1] = behind[s].first;
            auto [x2, y2] = rec(rec, behind[s].second);
            return cord[s] = {x1 + x2, y1 + y2};
        }
    };

    auto [a, b] = rec(rec, "SHOVEL");
    cout << a << "," << b << endl;
}