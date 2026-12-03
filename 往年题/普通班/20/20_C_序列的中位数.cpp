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
    vl a(n);
    rep(i, 0, n - 1) cin >> a[i];
    multiset<ll> s1, s2;
    rep(i, 0, n - 1) {
        if (sz(s1) == sz(s2)) {
            s1.insert(a[i]);
            if (!s2.empty() && *(--s1.end()) > *(s2.begin())) {
                auto val1 = *(--s1.end()), val2 = *s2.begin();
                s1.erase(--s1.end()), s2.erase(s2.begin());
                s1.insert(val2), s2.insert(val1);
            }
        } else {
            s2.insert(a[i]);
            if (!s2.empty() && *(--s1.end()) > *(s2.begin())) {
                auto val1 = *(--s1.end()), val2 = *s2.begin();
                s1.erase(--s1.end()), s2.erase(s2.begin());
                s1.insert(val2), s2.insert(val1);
            }
        }
        if (i % 2 == 0) cout << *(--s1.end()) << endl;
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
