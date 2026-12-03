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
    ll n;
    cin >> n;
    vector<array<ll, 3>> ma(n);
    rep(i, 0, n - 1) cin >> ma[i][0] >> ma[i][1] >> ma[i][2];
    vector<trl> ma2;
    rep(i, 0, n - 1) {
        rep(j, i + 1, n - 1) { ma2.emplace_back(i, j, (ma[i][0] - ma[j][0]) * (ma[i][0] - ma[j][0]) + (ma[i][1] - ma[j][1]) * (ma[i][1] - ma[j][1]) + (ma[i][2] - ma[j][2]) * (ma[i][2] - ma[j][2])); }
    }
    sort(all(ma2), [&](const trl& x, const trl& y) {
        auto [x1, y1, d1] = x;
        auto [x2, y2, d2] = y;
        if (d1 == d2) return (x1 == x2 ? y1 < y2 : x1 < x2);
        return d1 > d2;
    });
    for (auto& [x, y, z] : ma2) {
        cout << '(' << ma[x][0] << ',' << ma[x][1] << ',' << ma[x][2] << ")-(" << ma[y][0] << ',' << ma[y][1] << ',' << ma[y][2] << ")=" << fixed << setprecision(2) << sqrt(z) << endl;
    }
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
