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
const int maxn = 3e5+100;

template<typename X, typename Y> bool ckmin(X& x, const Y& y) { return (y < x) ? (x=y,1):0; }
template<typename X, typename Y> bool ckmax(X& x, const Y& y) { return (x < y) ? (x=y,1):0; }

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

void solve() {
    int n, k; cin >> n >> k;
    string s; cin >> s;
    auto go = [&] (int pl, int pw) {
        if (pw < 0) return 0LL;
        int pode = k;
        if (s[pl] != 'l') pode--;
        if (s[pw] != 'w') pode--;
        if (pode < 0) return 0LL;
        assert(pw < pl);
        int score = 0;
        for (int i = 0; i < pw; ++i) {
            if (s[i] == 'o') score++;
            else if (pode > 0) score++, pode--;
        }
        if (score == 0) return 0LL;
        return score + 2;
    };
    int pl = n-1, pw = n-2;
    for (int i = 0; i < n; ++i) if (s[i] == 'l') pl = i;
    for (int i = 0; i < n-1; ++i) if (s[i] == 'w') pw = i;
    int ans = go(n-1, n-2);
    //cout << ans << " ";
    ckmax(ans, go(n-1, pw));
    //cout << ans << " ";
    ckmax(ans, go(pl, pl-1));
    //cout << ans << " ";
    pw = -1;
    for (int i = 0; i < pl; ++i) if (s[i] == 'w') pw = i;
    ckmax(ans, go(pl, pw));
    cout << ans << endl;
}

int32_t main() {_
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
