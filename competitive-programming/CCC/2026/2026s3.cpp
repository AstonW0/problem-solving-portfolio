// https://dmoj.ca/problem/ccc26s3 
// Problem Type: Intermediate Math
// Points: 7 

// Note: This solution only gets the first 8 marks out of 15. 
// It does not solve the "non-adaptive" portion. 

#include <iostream>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    if (a > b) return gcd(b, a);
    if (a == 0) return b;
    return gcd(b % a, a);
}

int main() {
    int n;
    cin >> n;
    ll ci[n] = {};
    for (int i = 0; i < n; i++) cin >> ci[i];
    if (n == 2) {
        if (gcd(ci[0], ci[1]) > 1) {
            cout << "YES" << endl;
            cout << "1 1" << endl;
            cout << "1" << endl;
            cout << "2" << endl;
        } else {
            cout << "NO" << endl;
        }
        return 0;
    }
    if (n == 3) {
        ll sum = ci[0] + ci[1] + ci[2];
        for (int i = 0; i < 3; i++) {
            int j = (i + 1) % 3;
            if (gcd(ci[i], ci[j]) > 1) {
                cout << "YES" << endl;
                cout << "1 1" << endl;
                cout << i + 1 << endl;
                cout << j + 1 << endl;
                return 0;
            }
            if (gcd(ci[i], sum - ci[i]) > 1) {
                int other1 = (i + 1) % 3 + 1;
                int other2 = (i + 2) % 3 + 1;
                cout << "YES" << endl;
                cout << "1 2" << endl;
                cout << i + 1 << endl;
                cout << min(other1, other2) << " " << max(other1, other2) << endl;
                return 0;
            }
        }
        cout << "NO" << endl;
        return 0;
    }
    int a = 0;
    int ai = -1;
    int b = 0;
    int bi = -1;
    if (ci[0] % 2 == 0) {
        a = 1;
        ai = 0;
    } else if (ci[1] % 2 == 0) {
        a = 1;
        ai = 1;
    } else {
        a = 2;
        ai = 0;
    }
    if (ci[2] % 2 == 0) {
        b = 1;
        bi = 2;
    } else if (ci[3] % 2 == 0) {
        b = 1;
        bi = 3;
    } else {
        b = 2;
        bi = 2;
    }
    cout << "YES" << endl;
    cout << a << " " << b << endl;
    for (int i = 0; i < a; i++) cout << ai + i + 1 << " ";
    cout << endl;
    for (int i = 0; i < b; i++) cout << bi + i + 1 << " ";
    cout << endl;
    return 0;
}