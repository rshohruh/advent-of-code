#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    map<long long, int> mp;
    long long x;

    while (cin >> x) {
        mp[x]++;
    }

    vector<pair<int, long long>> a;
    for (auto [id, count] : mp) {
        a.push_back({count, id});
    }

    sort(a.begin(), a.end());

    cout << a[0].second * a[1].second * a[2].second << '\n';
}