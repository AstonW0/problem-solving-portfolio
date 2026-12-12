// https://dmoj.ca/problem/fibonacci2
// Problem Type: Advanced Math 
// Points: 17 

#include <iostream>
using namespace std;

typedef unsigned long long ll;
typedef pair<ll, ll> fib;

const int MOD = 1000000007;

void add(fib* k_p, fib* k1_p, fib n) {
    fib k = (*k_p);
    fib k1 = (*k1_p);
    fib kn = {n.first * k.first + n.second * k1.first, n.first * k.second + n.second * k1.second};
    kn.first %= MOD;
    kn.second %= MOD;
    
    fib k2 = {k.first + k1.first, k.second + k1.second};
    k2.first %= MOD;
    k2.second %= MOD;
    fib kn1 = {n.first * k1.first + n.second * k2.first, n.first * k1.second + n.second * k2.second};
    kn1.first %= MOD;
    kn1.second %= MOD;
    
    (*k_p) = kn;
    (*k1_p) = kn1;
}

void m10(fib* k, fib* k1) {
    add(k, k1, *k); // multiply by 2 (x2) 
    fib k_x2 = *k; // (x2)
    add(k, k1, *k); // multiply by 2 (x4) 
    add(k, k1, *k); // multiply by 2 (x8) 
    add(k, k1, k_x2); // add (x2) -> (x10) 
}

int main() {
    fib k = {1, 0}; // 0th fib -> 0 
    fib k1 = {0, 1}; // 1st fib -> 1 
    // {1, 1} 2nd fib -> 1 
    // {1, 2} 3rd fib -> 2 
    string n;
    cin >> n;
    fib f_p10 = {0, 1}; // 1st fib 
    fib f1_p10 = {1, 1}; // 2nd fib 
    for (int i = 0; i < n.size(); i++) {
        int v = (n[n.size() - 1 - i]) - '0';
        for (int rep = 0; rep < v; rep++) {
            add(&k, &k1, f_p10);
        }
        m10(&f_p10, &f1_p10);
    }
    cout << k.second << endl;
    return 0;
}