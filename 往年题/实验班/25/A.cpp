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
    ll n;
    cin >> n;
    vector<pll> ma(n);
    ll tot = 0;
    rep(i, 0, n - 1) cin >> ma[i].first >> ma[i].second, tot += ma[i].second;
    priority_queue<pll, vector<pll>, greater<>> q;
    ll ans = 0;
    rep(i, 0, n - 1) q.emplace(ma[i].first, ma[i].second);
    while (tot > 1) {
        auto [x, y] = q.top();
        q.pop();
        while (!q.empty() && q.top().first == x) {
            y += q.top().second;
            q.pop();
        }
        if (y % 2 == 0) {
            ans += x * y;
            q.emplace(2 * x, y / 2);
            tot -= y / 2;
            continue;
        } else {
            ans += x * (y - 1);
            if (y > 1) q.emplace(2 * x, y / 2);
            tot -= y / 2;
            auto [x1, y1] = q.top();
            q.pop();
            ans += x + x1;
            q.emplace(x + x1, 1);
            tot--;
            if (y1 > 1) q.emplace(x1, y1 - 1);
        }
    }
    cout << ans << endl;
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
