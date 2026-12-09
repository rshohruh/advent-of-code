#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

string s;
ll L0;

char get(ll p) {
    while(p > L0) {
        ll l = 1, r = 2e9;
        while(l < r) {
            ll mid = (l + r) / 2;
            if(L0 + mid * (mid + 1) / 2 >= p) r = mid;
            else l = mid + 1;
        }
        ll N = l;
        ll prev = L0 + N * (N - 1) / 2;
        ll j = p - prev;
        p = 2 * N - j;
    }
    return s[p - 1];
}

int main() {
    ll start, len;
    cin >> s >> start >> len;
    L0 = s.size();
    start += 100000000000000LL;
    string res;
    for (ll i = 0; i < len; i++) res += get(start + i);
    cout << res << endl;
}