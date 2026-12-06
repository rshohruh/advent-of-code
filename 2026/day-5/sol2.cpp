
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

using ll = long long;

int main() {
    string s;
    vector<pair<int, ll>> arr;

    while(cin >> s) {
        s.pop_back();
        s.erase(s.begin());

        if(s.find("->") != string::npos) {
            int num1 = stoi(s.substr(0, s.find("->")));
            int num2 = stoi(s.substr(s.find("->") + 2));
            arr.emplace_back(100 + num1, num2);
        } else if(isdigit(s[0])) {
            arr.emplace_back(1, stoi(s));
        } else if(s[0] == '*') {
            s.erase(s.begin());
            arr.emplace_back(2, stoi(s));
        } else if(s[0] == '/') {
            s.erase(s.begin());
            arr.emplace_back(3, stoi(s));
        } else if(s == "oct") {
            arr.emplace_back(4, -1);
        } else if(s == "bksp") {
            arr.emplace_back(5, -1);
        } else {
            assert(false);
        }
    }

    auto run = [&](ll cur, int pos) -> ll {
        if(arr[pos].first == 1) {
            if(cur == 0) cur = arr[pos].second;
            else cur = stoi(to_string(cur) + to_string(arr[pos].second));
        } else if(arr[pos].first == 2) {
            cur *= arr[pos].second;
        } else if(arr[pos].first == 3) {
            cur /= arr[pos].second;
        } else if(arr[pos].first >= 100) {
            int a = arr[pos].first - 100;
            int b = arr[pos].second;

            string t = to_string(cur);
            for(char &c : t) {
                if(c == a + '0') c = b + '0';
            }
            cur = stoi(t);
        } else if(arr[pos].first == 4) {
            if(cur > 0) {
                string t;
                while(cur > 0) {
                    t += cur % 8 + '0';
                    cur /= 8;
                }
                reverse(t.begin(), t.end());
                cur = stoi(t);
            }
        } else if(arr[pos].first == 5) {
            cur /= 10;
        } else {
            assert(false);
        }

        return cur;
    };

    vector<int> seen(10000);
    auto rec = [&](auto &&rec, int res) -> void {
        if(seen[res]) return;
        seen[res] = 1;
        for(int i = 0; i < arr.size(); ++i) {
            int cur = run(res, i);
            if(cur < 10000) rec(rec, cur);
        }
    };
    rec(rec, 0);
    int tot = 0;
    for(int i = 0; i < 10000; ++i) {
        if(seen[i]) tot += i;
    }
    cout << tot << '\n';
}
