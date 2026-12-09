#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    int start, len;
    cin >> s >> start >> len;
    for(int i = 0; s.size() <= start + len; ++i) {
        string cur = s.substr(i, i + 1);
        reverse(cur.begin(), cur.end());
        s += cur;
    }
    cout << s.substr(start - 1, len) << endl;
}