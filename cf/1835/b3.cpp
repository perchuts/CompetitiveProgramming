#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int ll
//#define gato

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

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

ii solve(int n, int m, int k, vector<int> a) {
    sort(all(a));
    vector<int> b, qtd, cands;
    for (int l = 0, r = 0; l != n; l = r) {
        while (r != n and a[r] == a[l]) r++;
        qtd.pb(r-l);
        if (a[l]) cands.pb(a[l]-1);
        if (a[l] != m) cands.pb(a[l]+1);
        cands.pb(a[l]);
        b.pb(a[l]);
    }
    cands.pb(0), cands.pb(m);
    sort(all(cands)), cands.erase(unique(all(cands)), end(cands));
    vector<int> lx, rx, ps(sz(b));
    for (int i = 0; i < sz(b); ++i) {
        if (i) ps[i] = ps[i-1];
        ps[i] += qtd[i];
    }
    auto get = [&] (int x) {
        int l, r;
        {
            int eu = int(upper_bound(all(b), x) - begin(b)) - 1;
            if (eu == -1 or ps[eu] < k) l = 0;
            else {
                int borda = upper_bound(all(ps), ps[eu] - k) - begin(ps);
                l = (b[borda]+1+x+1)/2;
            }
        }
        {
            int eu = lower_bound(all(b), x) - begin(b);
            if (eu == sz(b)) r = m;
            else {
                int borda = lower_bound(all(ps), (eu == 0 ? 0 : ps[eu-1])+k) - begin(ps);
                if (borda == sz(b)) r = m;
                else r = (b[borda]-1+x)/2;
            }
        }
        return r-l+1;
    };
    int eu = -1, borda = 0;
    for (auto c : cands) {
        while (eu < sz(b)-1 and b[eu+1] <= c) eu++;
        while (eu >= 0 and borda < sz(b) and ps[eu] - (borda ? ps[borda-1] : 0) >= k) borda++;
        if (borda == 0) lx.pb(0);
        else lx.pb((b[borda-1]+1+c+1)/2);
    }
    eu = sz(b);
    borda = eu-1;
    reverse(all(cands));
    for (auto c : cands) {
        while (eu and c <= b[eu-1]) eu--;
        while (~borda and ps[borda] - (eu > 0 ? ps[eu-1] : 0) >= k) borda--;
        if (borda == sz(b)-1) rx.pb(m);
        else rx.pb((b[borda+1]-1+c)/2);
    }
    reverse(all(cands));
    reverse(all(rx));
    int opt = 0, tot = 0;
    for (int i = 0; i < sz(cands); ++i) {
        int l = lx[i], r = rx[i];
        if (ckmax(tot, r-l+1)) opt = cands[i];
    }
    int ans = opt;
    for (int start = opt-1; start <= opt; ++start) {
        if (start < 0 or get(start) != tot) continue;
        int l = 0, r = start/2;
        while (l <= r) {
            int md = l + (r-l+1)/2;
            if (get(start-2*md) == tot) ckmin(ans, start - 2*md), l = md+1;
            else r = md-1;
        }
    }
    return {tot, ans};
}

ii brute(int n, int m, int k, vector<int> a) {
    vector<int> score(m+1);
    vector<int> qtd(m+1);
    for (auto x : a) qtd[x]++;
    for (int h = 0; h <= m; ++h) {
        int s = qtd[h];
        int lx = h, rx = h;
        while (s < k and (lx != -1 or rx != m+1)) {
            if (lx != -1) {
                --lx;
                if (lx >= 0) s += qtd[lx];
            }
            if (rx != m+1) {
                rx++;
                if (rx <= m) s += qtd[rx];
            }
        }
        for (int i = lx+1; i < rx; ++i) score[i]++;
    }
    int opt = 0, tot = 0;
    for (int i = 0; i <= m; ++i) {
        cout << score[i] << " ";
        if (ckmax(tot, score[i])) opt = i;
    }
    cout << endl;
    return {tot, opt};
}

int32_t main() {_
#ifndef gato
    int n, m, k; cin >> n >> m >> k;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    auto [x, y] = solve(n, m, k, a);
    cout << x << " " << y << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 10), m = rnd(1, 10), k = rnd(1, n+1);
        vector<int> a(n);
        for (auto& x : a) x = rnd(0, m);
        auto [t1, o1] = solve(n, m, k, a);
        auto [t2, o2] = brute(n, m, k, a);
        if (t1 != t2 or o1 != o2) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << " " << m << " " << k << endl;
            for (auto x : a) cout << x << " ";
            cout << endl;
            cout << "Solve: " << t1 << ' ' << o1 << endl;
            cout << "Brute: " << t2 << ' ' << o2 << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
