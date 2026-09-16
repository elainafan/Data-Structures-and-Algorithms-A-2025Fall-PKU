// 归并排序也是可以做的，这里为了方便就用BIT了
#include <bits/stdc++.h>
#define ll long long
#define lowbit(x) (x & (-x))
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
class Tree {
    vl tree;

public:
    Tree(int n) : tree(n) {}
    void add(int i, ll val) {
        for (int x = i; x < tree.size(); x += lowbit(x)) tree[x] += val;
        return;
    }
    ll pre(int x) {
        ll tem = 0;
        for (int i = x; i > 0; i -= lowbit(i)) tem += 1LL * tree[i];
        return tem;
    }
};
void solve() {
    ll n;
    cin >> n;
    vector<pll> ma(n);
    rep(i, 0, n - 1) cin >> ma[i].first >> ma[i].second;
    sort(all(ma), [&](const pll& x, const pll& y) {
        if (x.first == y.first) return x.second < y.second;
        return x.first < y.first;
    });
    ll maxx = 0;
    rep(i, 0, n - 1) maxx = max(maxx, ma[i].second);
    Tree cnt(maxx + 1), l(maxx + 1), r(maxx + 1), lr(maxx + 1);
    ll ans = 0;
    ll i = 0;
    while (i <= n - 1) {
        ll j = i;
        while (j <= n - 1 && ma[j].first == ma[i].first) j++;
        rep(k, i, j - 1) {
            ll cnt1 = cnt.pre(maxx) - cnt.pre(ma[k].second), l1 = l.pre(maxx) - l.pre(ma[k].second);
            ll r1 = r.pre(maxx) - r.pre(ma[k].second), lr1 = lr.pre(maxx) - lr.pre(ma[k].second);
            ans += ma[k].first * r1 - ma[k].first * ma[k].second * cnt1 - lr1 + ma[k].second * l1;
        }
        rep(k, i, j - 1) {
            cnt.add(ma[k].second, 1), l.add(ma[k].second, ma[k].first);
            r.add(ma[k].second, ma[k].second), lr.add(ma[k].second, ma[k].first * ma[k].second);
        }
        i = j;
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
