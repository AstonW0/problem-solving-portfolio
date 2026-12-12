// https://dmoj.ca/problem/ccc26s4
// Problem Types: Data Structures, Greedy Algorithms 
// Points: 15 

#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
typedef __gnu_pbds::tree<int, __gnu_pbds::null_type, std::less_equal<int>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update> ordered_multiset;

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int main() {
    int n;
    ll k;
    cin >> n >> k;
    int ci[n] = {};
    for (int i = 0; i < n; i++) cin >> ci[i];
    ordered_multiset oms;
    ordered_multiset omszero;
    int invs[n] = {};
    vector<int> zeros;
    vector<pii> sorted;
    int minside = 0;
    for (int i = n - 1; i >= 0; i--) {
        if (ci[i] == 0) {
            zeros.push_back(i);
        } else {
            invs[i] = oms.order_of_key(ci[i]);
            minside = max(minside, (int)omszero.order_of_key(ci[i]));
            sorted.push_back({invs[i], -ci[i]});
            omszero.insert(ci[i]);
        }
        oms.insert(ci[i]);
    }
    sort(sorted.begin(), sorted.end());
    // for (int i = 0; i < n; i++) cout << invs[i] << " ";
    // cout << endl;
    // for (pii e : sorted) cout << e.first << ", " << e.second << endl;
    int low = minside - 1;
    int high = n;
    while (low < high) {
        // cout << "================" << endl;
        int mid = low + (high - low + 1) / 2;
        ll needed = 0;
        bool check = true;
        if (mid < minside) check = false;
        multiset<int> left;
        int index = sorted.size() - 1;
        for (; index >= 0; index--) {
            if (sorted[index].first <= mid) break;
            // cout << "ADD: " << sorted[index].second << endl;
            left.insert(sorted[index].second);
        }
        index++;
        ll sum = 0;
        for (int i = 0; i < zeros.size() + 1; i++) {
            // cout << i << endl;
            for (; index < sorted.size(); index++) {
                // cout << index << endl;
                if (sorted[index].first > mid + i) break;
                // cout << "REM: " << sorted[index].second << endl;
                left.erase(left.lower_bound(sorted[index].second));
            }
            // cout << "e" << endl;
            if (left.size() == 0) break; 
            sum -= (*left.begin());
        }
        // cout << "e" << endl;
        // cout << low << " " << high << ": " << mid << ", " << sum << endl;
        check &= (sum <= k);
        if (!check) {
            low = mid; 
        } else {
            high = mid - 1;
        }
    }
    cout << low + 1 << endl;
    return 0;
}