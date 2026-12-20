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

ii solve(int n, int m, int k, vector<int>& a) {
    sort(all(a));
    int T = 0;
    for (int l = 0, r = 0; l != n; l = r) {
        while (r != n and a[r] == a[l]) r++;
        ++T;
    }
    vector<int> b(T), ps(T), cands(5*T);
    int h1 = 0, h2 = 0;
    for (int l = 0, r = 0; l != n; l = r) {
        while (r != n and a[r] == a[l]) r++;
        if (h1) ps[h1] = ps[h1-1];
        ps[h1] += r-l;
        cands[h2++] = a[l];
        if (a[l]) cands[h2++] = a[l]-1;
        if (a[l] != m) cands[h2++] = a[l]+1;
        if (a[l]+2 <= m) cands[h2++] = a[l]+2;
        if (a[l] >= 2) cands[h2++] = a[l]-2;
        b[h1++] = a[l];
    }
    cands.pb(0), cands.pb(m);
    sort(all(cands)), cands.erase(unique(all(cands)), end(cands));
    vector<int> lx(sz(cands)), rx(sz(cands));
    int eu = -1, borda = 0;
    for (int i = 0; i < sz(cands); ++i) {
        int c = cands[i];
        while (eu < sz(b)-1 and b[eu+1] <= c) eu++;
        while (eu >= 0 and borda < sz(b) and ps[eu] - (borda ? ps[borda-1] : 0) >= k) borda++;
        if (borda == 0) lx[i] = 0;
        else lx[i] = (b[borda-1]+1+c+1)/2;
    }
    eu = sz(b);
    borda = eu-1;
    for (int i = sz(cands)-1; ~i; --i) {
        int c = cands[i];
        while (eu and c <= b[eu-1]) eu--;
        while (~borda and ps[borda] - (eu > 0 ? ps[eu-1] : 0) >= k) borda--;
        if (borda == sz(b)-1) rx[i] = m;
        else rx[i] = (b[borda+1]-1+c)/2;
    }
    int opt = 0, tot = 0;
    for (int i = 0; i < sz(cands); ++i) {
        int l = lx[i], r = rx[i];
        if (ckmax(tot, r-l+1)) opt = cands[i];
    }
    return {tot, opt};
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
        //cout << score[i] << " ";
        if (ckmax(tot, score[i])) opt = i;
    }
    //cout << endl;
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
        int n = rnd(1, 30), m = rnd(1, 30), k = rnd(1, n+1);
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
