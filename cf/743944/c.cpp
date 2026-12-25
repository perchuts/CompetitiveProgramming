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
// Convex Hull Trick Dinamico
//
// para double, use LINF = 1/.0, div(a, b) = a/b
// update(x) atualiza o ponto de intersecao da reta x
// overlap(x) verifica se a reta x sobrepoe a proxima
// add(a, b) adiciona reta da forma ax + b
// query(x) computa maximo de ax + b para entre as retas
//
// O(log(n)) amortizado por insercao
// O(log(n)) por query

using ld = long double;
struct Line {
	mutable ld a, b, p;
    ii orig;
	bool operator<(const Line& o) const { return a < o.a; }
	bool operator<(ll x) const { return p < x; }
};

const ld LINF = 1/.0;
struct dynamic_hull : multiset<Line, less<>> {
	ld div(ld a, ld b) { 
        return a/b;
	}
	
	void update(iterator x) {
		if (next(x) == end()) x->p = LINF;
		else if (x->a == next(x)->a) x->p = x->b >= next(x)->b ? LINF : -LINF;
		else x->p = div(next(x)->b - x->b, x->a - next(x)->a);
	}

	bool overlap(iterator x) {
		update(x);
		if (next(x) == end()) return 0;
		if (x->a == next(x)->a) return x->b >= next(x)->b;
		return x->p >= next(x)->p;
	}
		
	void add(int a, int b) {
		auto x = insert({ld(1.0L/a), ld(b), 0, {a, -b}});
		while (overlap(x)) erase(next(x)), update(x);
		if (x != begin() and !overlap(prev(x))) x = prev(x), update(x);
		while (x != begin() and overlap(prev(x))) 
			x = prev(x), erase(next(x)), update(x);
	}
	
	 ii query(ld x) {
		assert(!empty());
		auto l = *lower_bound(x);
		return l.orig;
	}
};
int solve(int n, vector<int> a) {
    {
        set<ii> s;
        for (int i = 0; i < n; ++i) s.insert({a[i], -i});
        vector<int> b;
        int ptr = 0;
        while (!s.empty()) {
            auto [val, pos] = *begin(s);
            b.pb(val);
            while (ptr <= -pos) s.erase({a[ptr], -ptr}), ptr++;
        }
        n = sz(b), swap(b, a);
    }
    vector<int> dp(n+1);
    dynamic_hull cht;
    cht.add(a[0], 0);
    for (int i = 1; i <= n; ++i) {
        dp[i] = 1 + dp[i-1];
        auto [ax, b] = cht.query(-a[i-1]);
        ckmin(dp[i], (a[i-1]+ax-1)/ax + b);
        if (i != n) cht.add(a[i], -dp[i]);
    }
    return dp[n];
}

int brute(int n, vector<int> a) {
    vector<int> dp(n+1);
    for (int i = 1; i <= n; ++i) {
        int mn = a[i-1];
        dp[i] = i;
        for (int j = i; j >= 1; --j) {
            ckmin(mn, a[j-1]);
            ckmin(dp[i], dp[j-1] + (a[i-1]+mn-1)/mn);
        }
    }
    return dp[n];
}

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
    while(t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (auto& x : a) cin >> x;
        cout << solve(n, a) << endl;
    }
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 20);
        vector<int> a(n);
        for (auto& x : a) x = rnd(1, 1e18);
        int my = solve(n, a), ans = brute(n, a);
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
