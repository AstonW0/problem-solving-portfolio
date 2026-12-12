// https://dmoj.ca/problem/primebag
// Problem Type: Intermediate Math 
// Points: 20 

#include <iostream>
using namespace std;

typedef __int128_t int128;
typedef long long ll;

ll MOD;
ll invp;

ll llfexpo(ll base, ll expo) {
    ll ans = 1;
    ll power = base;
    ll cur = expo;
    while (cur) {
        if ((cur & 1) != 0) ans = (ans * power) % MOD;
        power = (power * power) % MOD;
        cur >>= 1;
    }
    return ans;
}

int128 fexpo(ll base, ll expo, ll MOD1) {
    int128 ans = 1;
    int128 power = base;
    ll cur = expo;
    while (cur) {
        if ((cur & 1) != 0) ans = (ans * power) % MOD1;
        power = (power * power) % MOD1;
        cur >>= 1;
    }
    return ans;
}

int main() {
    int p;
    cin >> p;
    ll p2 = ((ll) p) * p;
    MOD = p;
    invp = p - 2;
    
    ll factn = 1; 
    for (int i = 1; i < p; i++) factn = (factn * i) % MOD;
    ll invfactnr = llfexpo(factn, invp);
    ll factr = 1;

    int MAXIMUM = (5 * p - 1) / 17;
    ll rem = 0;
    ll choose;
    for (int i = 1; i <= MAXIMUM; i++) {
        choose = (((factn * llfexpo(factr, invp)) % MOD) * invfactnr) % MOD;
        rem = (rem + choose) % MOD;
        factr = (factr * (i + 1)) % MOD;
        invfactnr = (invfactnr * (p - i)) % MOD;
    }
    int128 rem128 = rem;
    rem128 = (rem128 * p + 1) % p2;
    ll ans = (fexpo(2, p, p2) - rem128 + p2) % p2;
    cout << ans << endl;
    return 0;
}