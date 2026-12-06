#include <bits/stdc++.h>
#define ll long long
#define rep(i, x, y) for (ll i = x; i <= y; i++)
#define frep(i, x, y) for (ll i = x; i >= y; i--)
#define all(x) (x).begin(), (x).end()
#define all2(x) (x).rbegin(), (x).rend()
#define sz(a) (int)a.size()
#define pll pair<ll, ll>
#define trl tuple<ll, ll, ll>
#define vi vector<int>
#define vl vector<ll>
#define vvl vector<vector<ll>>
using namespace std;
using i128 = __int128_t;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
constexpr ll INF = LLONG_MAX / 3;
constexpr ll MOD = 998244353;
void solve() {
    string s, p;
    cin >> s >> p;
    ll n = sz(s);
    bool flag = true;
    ll idx = -1;
    rep(i, 0, n - 1) {
        if (p[i] == '1') {
            flag = false, idx = i;
            break;
        }
    }
    if (flag) {
        cout << "chika" << endl;
        return;
    }
    string cur = s.substr(idx), cur2 = p.substr(idx);
    s = cur + '#' + s, p = cur2 + '#' + p;
    n = sz(s);
    ll m = sz(cur);
    auto zfunc = [&](const string& s) -> vl {
        ll n = s.size();
        vl z(n);
        ll l = 0, r = 0;
        rep(i, 1, n - 1) {
            if (i <= r) z[i] = min(z[i - l], r - i + 1);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
                l = i, r = i + z[i];
                z[i]++;
            }
        }
        z[0] = n;
        return z;
    };
    auto lcp = zfunc(s);
    ll mn = INF, mx = 0;
    rep(i, 0, n - 1) {
        if (p[i] == '1')
            mn = min(mn, lcp[i]);
        else
            mx = max(mx, lcp[i]);
    }
    if (mx >= mn) {
        cout << -1 << endl;
        return;
    }
    cout << s.substr(0, mn) << endl;
    return;
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    // int t;
    // cin >> t;
    // while (t--) {
    solve();
    //}
    return 0;
}