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
    vl h(n), c(n);
    rep(i, 0, n - 1) cin >> h[i];
    rep(i, 0, n - 1) cin >> c[i];
    auto tem = h;
    vl res(n);
    frep(i, n - 1, 0) {
        ll tem2 = i;
        vl path;
        path.push_back(i);
        rep(j, 1, c[i]) tem2 = (tem2 - 1) / 2, path.push_back(tem2);
        res[i] = tem[tem2];
        frep(j, c[i], 1) tem[path[j]] = tem[path[j - 1]];
    }
    vl heap(n);
    bool flag = true;
    rep(i, 0, n - 1) {
        heap[i] = res[i];
        ll cnt = 0, tem2 = i;
        while (tem2) {
            if (heap[(tem2 - 1) / 2] < heap[tem2]) break;
            swap(heap[(tem2 - 1) / 2], heap[tem2]);
            tem2 = (tem2 - 1) / 2;
            cnt++;
        }
        if (cnt != c[i]) {
            flag = false;
            break;
        }
    }
    cout << (flag && heap == h ? "YES" : "NO") << endl;
    if (flag && heap == h)
        for (auto& x : res) cout << x << ' ';
    cout << endl;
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
