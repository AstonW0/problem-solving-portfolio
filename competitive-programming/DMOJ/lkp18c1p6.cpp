// https://dmoj.ca/problem/lkp18c1p6
// Problem Type: Data Structures
// Points: 20 

#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
typedef pair<pii, int> piii;
const int p2[18 + 1] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144};
const ll INF = 34359738367;

const int sz = 262144;
vector<vector<ll> > mem(2 * sz - 1); 
vector<int> rleft(2 * sz - 1);
vector<int> rright(2 * sz - 1);

void prop(int i, int t=-1) {
    if (t == -1) {
        mem[i][0] = min(mem[2 * i + 1][0], mem[2 * i + 2][0]);
        mem[i][1] = min(mem[2 * i + 1][1], mem[2 * i + 2][1]);
    } else {
        mem[i][t] = min(mem[2 * i + 1][t], mem[2 * i + 2][t]);
    }
}

void setup(ll v=INF) {
    for (int i = 0; i < 2 * sz - 1; i++) mem[i].resize(2);
    for (int i = 0; i < sz; i++) {
        mem[sz - 1 + i][0] = v;
        mem[sz - 1 + i][1] = v;
        rleft[sz - 1 + i] = i;
        rright[sz - 1 + i] = i;
    }
    for (int i = sz - 2; i >= 0; i--) {
        int lc = 2 * i + 1;
        int rc = 2 * i + 2;
        prop(i);
        rleft[i] = rleft[lc];
        rright[i] = rright[rc];
    }
}

void reset(ll v=INF) {
    for (int i = 0; i < sz; i++) mem[sz - 1 + i][0] = mem[sz - 1 + i][1] = v;
    for (int i = sz - 2; i >= 0; i--) prop(i);
}

void update(int i, ll v, int t) {
    if (v > mem[sz - 1 + i][t]) return;
    mem[sz - 1 + i][t] = v;
    int cur = sz - 1 + i;
    while (cur != 0) {
        cur = (cur - 1) / 2;
        prop(cur, t);
    }
}

ll query(int ql, int qr, int t, int i=0) {
    int rl = rleft[i];
    int rr = rright[i];
    if (ql <= rl && rr <= qr) return mem[i][t];
    if (rr < ql || rl > qr) return INF;
    ll qcl = query(ql, qr, t, 2 * i + 1);
    ll qcr = query(ql, qr, t, 2 * i + 2);
    return min(qcl, qcr);
}

int main() {
    int n;
    cin >> n;
    pii ci[n + 1] = {};
    for (int i = 1; i <= n; i++) cin >> ci[i].first >> ci[i].second;
    int m;
    cin >> m;
    pii bi[m + 1] = {};
    for (int i = 1; i <= m; i++) cin >> bi[i].first >> bi[i].second;
    
    set<int> ycomp;
    for (int i = 1; i <= n; i++) ycomp.insert(ci[i].second);
    for (int i = 1; i <= m; i++) ycomp.insert(bi[i].second);
    map<int, int> ytoi;
    int ny = ycomp.size();
    auto it = ycomp.begin();
    for (int i = 0; i < ny; it++, i++) ytoi[(*it)] = i;

    piii events[n + m] = {};
    for (int i = 1; i <= n; i++) events[i - 1] = {ci[i], i};
    for (int i = 1; i <= m; i++) events[n + i - 1] = {bi[i], -i};
    sort(events, events + n + m); 
    ll best[n + 1] = {};
    for (int i = 1; i <= n; i++) best[i] = INF;
    setup();
    for (int eidx = 0; eidx < n + m; eidx++) {
        piii event = events[eidx];
        int x = event.first.first;
        int y = event.first.second;
        int i = event.second;
        if (i > 0) {
            int split = ytoi[y];
            best[i] = min(best[i], min(query(split, ny - 1, 0) - y, query(0, split, 1) + y) + x);
        } else {
            int split = ytoi[y];
            update(split, (-x + y), 0);
            update(split, (-x - y), 1);
        }
    }
    reset();
    for (int eidx = n + m - 1; eidx >= 0; eidx--) {
        piii event = events[eidx];
        int x = event.first.first;
        int y = event.first.second;
        int i = event.second;
        if (i > 0) {
            int split = ytoi[y];
            best[i] = min(best[i], min(query(split, ny - 1, 0) - y, query(0, split, 1) + y) - x);
        } else {
            int split = ytoi[y];
            update(split, (x + y), 0);
            update(split, (x - y), 1);
        }
    }
    ll ans = 0;
    for (int i = 1; i <= n; i++) ans += best[i];
    cout << ans << endl;
    return 0;
}