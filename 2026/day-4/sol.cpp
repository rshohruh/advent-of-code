#include <iostream>
using namespace std;
int main() {
    vector<string> a;
    string s;
    while(cin >> s) a.push_back(s);
    int tot = 0;
    auto same = [&](char a, char b) {
        if(a == '?' || b == '?') return true;
        return a == b;
    };

    for(auto s: a) {
        int n = (int) s.size();
        for(int k = 1; k <= n; ++k) {
            bool ok = true;
            string t = s;
            for(int i = 0; i < n; ++i) {
                if(!same(t[i], t[i % k])) ok = false;
                if(t[i] != '?') t[i % k] = t[i];
            }
            if(ok) {
                cout << s << " -> " << k << endl;
                tot += k;
                break;
            }
        }
    }
    cout << tot << endl;
}