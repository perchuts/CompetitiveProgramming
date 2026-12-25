#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
//#define endl '\n'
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
const int mod = (119<<23)+1;
const int maxn = 3e5+100;

template<typename X, typename Y> bool ckmin(X& x, const Y& y) { return (y < x) ? (x=y,1):0; }
template<typename X, typename Y> bool ckmax(X& x, const Y& y) { return (x < y) ? (x=y,1):0; }

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}
// Aritmetica Modular
//
// O mod tem q ser primo

template<int p> struct mod_int {
	ll expo(ll b, ll e) {
		ll ret = 1;
		while (e) {
			if (e % 2) ret = ret * b % p;
			e /= 2, b = b * b % p;
		}
		return ret;
	}
	ll inv(ll b) { return expo(b, p-2); }

	using m = mod_int;
	int v;
	mod_int() : v(0) {}
	mod_int(ll v_) {
		if (v_ >= p or v_ <= -p) v_ %= p;
		if (v_ < 0) v_ += p;
		v = v_;
	}
	m& operator +=(const m& a) {
		v += a.v;
		if (v >= p) v -= p;
		return *this;
	}
	m& operator -=(const m& a) {
		v -= a.v;
		if (v < 0) v += p;
		return *this;
	}
	m& operator *=(const m& a) {
		v = v * ll(a.v) % p;
		return *this;
	}
	m& operator /=(const m& a) {
		v = v * inv(a.v) % p;
		return *this;
	}
	m operator -(){ return m(-v); }
	m& operator ^=(ll e) {
		if (e < 0) {
			v = inv(v);
			e = -e;
		}
		v = expo(v, e);
		// possivel otimizacao:
		// cuidado com 0^0
		// v = expo(v, e%(p-1)); 
		return *this;
	}
	bool operator ==(const m& a) { return v == a.v; }
	bool operator !=(const m& a) { return v != a.v; }

	friend istream& operator >>(istream& in, m& a) {
		ll val; in >> val;
		a = m(val);
		return in;
	}
	friend ostream& operator <<(ostream& out, m a) {
		return out << a.v;
	}
	friend m operator +(m a, m b) { return a += b; }
	friend m operator -(m a, m b) { return a -= b; }
	friend m operator *(m a, m b) { return a *= b; }
	friend m operator /(m a, m b) { return a /= b; }
	friend m operator ^(m a, ll e) { return a ^= e; }
};

typedef mod_int<(int)mod> mint;
mint solve(int n, vector<int> a) {
    int N = *max_element(all(a));
    vector<int> foi(N+1, 0), vi(N+1);
    vector<mint> ps(n+1, 1);
    array<vector<int>, 2> v;
    for (int i = 1; i <= n; ++i) ps[i] = 2 * ps[i-1];
    int qtd = 0;
    for (int i = 0; i < n; ++i) qtd += vi[a[i]] == 0, vi[a[i]] = 1;
    for (int i = 0; i < n; ++i) vi[a[i]] = 0;
	vector<int> par(N+1), lvl(N+1);
	iota(all(par), 0);
	auto findp = [&] (auto&& self, int u) -> int {
		return par[u] = (par[u] == u ? u : self(self, par[u]));
	};
	auto unite = [&] (int u, int v) {
		u = findp(findp, u), v = findp(findp, v);
		if (u == v) return;
		if (lvl[u] < lvl[v]) swap(u, v);
		par[v] = u;
		lvl[u] += (lvl[u] == lvl[v]);
	};
    for (int i = 0; i < n; ++i) {
        vi[a[i]] = 1;
        v[foi[a[i]]].pb(a[i]);
		if (foi[a[i]] == 0 and sz(v[0]) > sz(v[1])+1) unite(v[0].back(), v[0][sz(v[0])-2]);
        if (foi[a[i]] == 1 and v[0][sz(v[1])-1] != a[i]) break;
        foi[a[i]] ^= 1;
    }
    if (v[0] != v[1]) return ps[qtd-1];
	int comps = 0;
	for (int i = 1; i <= N; ++i) if (findp(findp, i) == i and vi[i]) comps++;
    return (ps[qtd]-ps[comps])/2;
}
mint brute(int n, vector<int> a) {
    mint ans = 0;
    for (int i = 0; i < (1 << n); ++i) {
        array<vector<int>, 2> v;
        map<int, int> cols;
        bool ok = 1;
        for (int j = 0; j < n; ++j) {
            int color = (i >> j & 1);
            if (cols.count(a[j])) ok &= cols[a[j]] != color;
            cols[a[j]] = color;
            v[color].pb(a[j]);
        }
        ok &= (v[0] < v[1]);
        ans += ok;
    }
    return ans;
}

int32_t main() {_
#ifndef gato
    int n; cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << solve(n, a) << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(1,10);
        vector<int> a(n);
        for (auto& x : a) x = rnd(1, 4);
        mint my = solve(n, a), ans = brute(n, a);
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            for (auto x : a) cout << x << " ";
            cout << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
