// https://dmoj.ca/problem/ccc26s2
// Problem Type: Data Structures 
// Points: 7 

#include <iostream>
using namespace std;

int main() {
    int n, l, q;
    cin >> n >> l >> q;
    int arr[n + 2] = {};
    for (int rep = 0; rep < l; rep++) {
        int c, r;
        cin >> c >> r;
        arr[max(1, c - r)]++;
        arr[min(n, c + r) + 1]--;
    }
    int psum[n + 2] = {};
    for (int i = 1; i <= n; i++) psum[i] = psum[i - 1] + arr[i];
    for (int rep = 0; rep < q; rep++) {
        int s;
        cin >> s;
        cout << (psum[s] > 0 ? 'Y' : 'N') << endl;
    }
    return 0;
}
