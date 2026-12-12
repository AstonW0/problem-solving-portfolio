// https://dmoj.ca/problem/ccc26s1 
// Problem Type: Implementation 
// Points: 5 

#include <iostream>
#include <set>
using namespace std;

typedef long long ll;

int main() {
    ll a, b, k;
    int t;
    cin >> a >> b >> k >> t;
    ll d = abs(b - a);
    ll r = d % k;
    ll i = d / k;
    set<ll> test;
    for (int off_i = -5; off_i <= 5; off_i++) {
        ll new_i = (i + off_i);
        if (new_i < 0) continue;
        ll left = abs(d - new_i * k);
        for (int extra = 0; extra <= 4; extra += 2) test.insert(new_i + left + extra);
    }
    // if (r == 0) {
    //     test.insert(i);
    //     test.insert(i + k - 1);
    //     test.insert(i + 2);
    // } else {
    //     if (i > 0) {
    //         test.insert((i - 1) + k + r);
    //         test.insert((i - 1) + k + r + 2);
    //     }
    //     test.insert(i + r);
    //     test.insert(i + r + 2);
    //     test.insert((i + 1) + (k - r) + 2);
    //     test.insert((i + 1) + (k - r));
    // }
    auto it = test.begin();
    if (t == 2) it++;
    cout << (*it) << endl;
    return 0;
}