// https://dmoj.ca/problem/btoi15p5
// Problem Type: Ad Hoc 
// Points: 15 

#include <iostream>
#include <set>
using namespace std;

int main() {
    int n;
    cin >> n;
    int vi[n] = {};
    for (int i = 0; i < n; i++) cin >> vi[i];
    int n2 = (n+1)/2;
    // sums of size n2 
    int sums[n] = {};
    for (int i = 0; i < n2; i++) sums[0] += vi[i];
    int j = 0;
    for (int i = n2; i != n2-1; i=(i+1)%n,j=(j+1)%n) sums[(j+1)%n] = sums[j] + vi[i] - vi[j];
    // minimums of size n2 
    multiset<int> ms;
    for (int i = 0; i < n2; i++) ms.insert(sums[i]);
    int ans = (*ms.begin());
    j = 0;
    for (int i = n2; i != n2-1; i=(i+1)%n,j=(j+1)%n) {
        ms.erase(ms.lower_bound(sums[j]));
        ms.insert(sums[i]);
        ans = max(ans, *ms.begin());
    }
    cout << ans << endl;
    return 0;
}