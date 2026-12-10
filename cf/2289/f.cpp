#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int ll

using namespace std;

using ll = long long;
using ull = unsigned long long;
using ii = pair<int,int>;
using iii = tuple<int,int,int>;

const int inf = 2e9+1;
const int mod = 1e9+7;
const int maxn = 1e6+1;

template<typename X, typename Y> bool ckmin(X& x, const Y& y) { return (y < x) ? (x=y,1):0; }
template<typename X, typename Y> bool ckmax(X& x, const Y& y) { return (x < y) ? (x=y,1):0; }

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

int cr[maxn], sqf[maxn], qt[maxn], good[maxn], val[maxn];

void solve() {
    int n; cin >> n;
    int ans = 0;
    for (int i = 1; i <= n; ++i) qt[sqf[i]]++;
    for (int g = 1; g <= n; ++g) {
        if (qt[g] == 0) continue;
        int m = 0;
        for (int d = 1; d*g <= n; ++d) {
            if (qt[d*g]*qt[d]) good[m] = d, val[m++] = qt[d*g];
        }
        for (int i = 0; i < m; ++i) {
            int a = good[i], s = 0;
            for (int j = 0; j < m; ++j) {
                int k = good[j]*a;
                if (k > n) break;
                s += qt[k] * val[j];
            }
            ans += s * val[i];
        }
    }
    for (int i = 1; i <= n; ++i) qt[sqf[i]]--;
    cout << ans << endl;
}

int32_t main() {_
    int n = 1000000;
    sqf[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (cr[i]) {
            if (i % (cr[i] * cr[i]) == 0) sqf[i] = sqf[i/(cr[i]*cr[i])];
            else sqf[i] = sqf[i/cr[i]] * cr[i];
            continue;
        }
        cr[i] = i;
        sqf[i] = i;
        for (int j = i*i; j <= n; j += i) {
                if (cr[j] == 0) cr[j] = i;
        }
    }
#ifndef gato
    int t = 1; cin >> t;
    while(t--) solve();
#else
    int t = 1;
    while (true) {
        int my = solve(), ans = brute();
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
