#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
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

const int grandao = 200000;

int solve(int n, vector<array<int, 2>> op) {
    vector<int> alive(6*grandao+1); map<int, int> a2;
    auto add = [&] (int& x, int y) { x += y; if (x >= mod) x -= mod; };
    int S = 0, mult = 1, mmult = 1, mode = 0, inv2 = (mod+1)/2;
    for (int i = 0; i < n; ++i) {
        if (mode == 0 and S >= grandao) {
            for (int j = 0; j <= 6*grandao; ++j) if (alive[j]) {
                a2[j] = alive[j]*mult%mod;
                alive[j] = 0;
            }
            mode = mult = 1;
        }
        if (op[i][0] == 2) S += op[i][1];
        else if (op[i][0] == 1) {
            if (mode) add(a2[op[i][1]+S], 1);
            else add(alive[op[i][1]+S], mmult);
        } else {
            S += S;
            if (S >= 2*grandao) { S /= 2; continue; }
            if (S == 0) { add(mult, mult), mmult = mmult*inv2%mod; continue; }
            if (mult != 1) {
                for (auto& x : alive) x = x * mult % mod;
                mult = mmult = 1;
            }
            for (int j = 6*grandao-S/2; j; --j) add(alive[j+S/2], alive[j]);
        }
    }
    int ans = 0;
    for (int i = S+1; i <= 6*grandao; ++i) add(ans, alive[i]*mult%mod);
    for (auto [x, y] : a2) if (x > S) add(ans, y);
    return ans;
}

int brute(int n, vector<array<int, 2>> op) {
    vector<int> alive;
    auto dmg = [&] (int k) {
        while (!alive.empty() and alive.back() <= k) alive.pop_back();
        for (auto& x : alive) x -= k;
    };
    auto add = [&] (int k) {
        int l = 0, r = sz(alive)-1, z = sz(alive);
        while (l <= r) {
            int md = l + (r-l+1)/2;
            if (alive[md] <= k) z = md, r = md-1;
            else l = md+1;
        }
        alive.insert(begin(alive)+z, k);
    };
    auto perform = [&] (auto&& self, int i) -> void {
        for (int j = 0; j < i; ++j) {
            if (op[j][0] == 1) add(op[j][1]);
            if (op[j][0] == 2) dmg(op[j][1]);
            if (op[j][0] == 3) self(self, j);
        }
    };
    for (int i = 0; i < n; ++i) {
        if (op[i][0] == 1) add(op[i][1]);
        if (op[i][0] == 2) dmg(op[i][1]);
        if (op[i][0] == 3) perform(perform, i);
    }
    return sz(alive);
}

int32_t main() {_
#ifndef gato
    int n; cin >> n;
    vector<array<int, 2>> op(n);
    for (int i = 0; i < n; ++i) {
        cin >> op[i][0];
        if (op[i][0] != 3) cin >> op[i][1];
    }
    cout << solve(n, op) << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 15);
        vector<array<int, 2>> op(n);
        for (auto& x : op) {
            x[0] = rnd(1, 2);
			if (x[0] == 2) x[0] = 3;
			else x[1] = rnd(1, 200000);
        }
        int my = solve(n, op), ans = brute(n, op);
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            for (auto [x, y] : op) {
                cout << x << " ";
                if (x != 3) cout << y;
                cout << endl;
            }
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}

