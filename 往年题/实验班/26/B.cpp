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
void solve() {
    ll n, m;
    cin >> n >> m;
    string s, t;
    cin >> s >> t;
    vl res;
    auto kmp = [&](const string& pattern) -> vl {
        int m = sz(pattern);
        int cnt = 0;
        vl pi(m);
        rep(i, 1, m - 1) {
            char b = pattern[i];
            while (cnt && pattern[cnt] != b) cnt = pi[cnt - 1];
            if (pattern[cnt] == b) cnt++;
            pi[i] = cnt;
        }
        return pi;
    };
    vl pi = kmp(t);
    ll cnt = 0;
    rep(i, 0, n + m - 2) {
        while (cnt && t[cnt] != s[i % n]) cnt = pi[cnt - 1];
        if (t[cnt] == s[i % n]) cnt++;
        if (cnt == m) {
            cnt = pi[cnt - 1];
            if (i - m + 2 <= n) res.push_back(i - m + 2);
        }
    }
    cout << sz(res) << endl;
    for (auto& p : res) cout << p << ' ';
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
