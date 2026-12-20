#include <bits/stdc++.h>
#define int ll
#define pb push_back
#define _ ios_base::sync_with_stdio(0);cin.tie(0);

using namespace std;

using ll = long long;

const int mod = (119<<23)+1;

void solve() {
        int n, k; cin >> n >> k;
        vector<int> a(n), used(n);
        for (auto& x : a) cin >> x;
        for (int i = 0; i < n; ++i) {
                if (a[i] <= 0) continue;
                if (a[i] > i or i+k >= n) {
                        cout << 0 << endl;
                        return;
                }
        }
        int ans = 1;
        for (int i = n-1; ~i; --i) {
                int ways = 1;
                if (i >= k) {
                        if (a[i-k] > 0) continue;
                        if (a[i-k] == -1) {
                ways = i-k+1 + min(i+1, k);
                        } else {
                ways = min(i, k)+1;
                        }
                } else {
                ways = i+1;
                }
                ans = ans * ways % mod;
        }
        cout << ans << endl;
}

int32_t main() {_
        int t; cin >> t;
        while (t--) solve();
}
