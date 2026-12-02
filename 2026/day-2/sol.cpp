// write here
#include <iostream>
using namespace std;
int main() {
    string s; cin >> s;
    vector<int> freq(200);
    for(char c: s) freq[c] ++;
    string t = "roygbv";
    int last = 0;
    int tot = 0;
    for(char c: s) {
        int cur = t.find(c);
        int dist = cur - last;
        if(dist <= 0) dist += 6;
        tot += dist;
        last = cur;
    }
    cout << tot << endl;
}