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
void solve(ll k, string s) {
    ll n = sz(s);
    vl a(1);
    vector<pll> ma;
    ma.emplace_back(-1, -1);
    stack<pll> st;
    ll rt = -1;
    ll i = 0;
    while (i <= n - 1) {
        if (s[i] == '(') {
            i++;
            if (s[i] == ')') {
                i++;
                if (!st.empty()) st.top().second++;
            } else {
                ll val = 0;
                bool flag = true;
                if (s[i] == '-') flag = false, i++;
                while (i <= n - 1 && s[i] >= '0' && s[i] <= '9') {
                    val = val * 10 + (s[i] - '0'), i++;
                }
                if (!flag) val = -val;
                a.push_back(val), ma.emplace_back(-1, -1);
                ll id = sz(a) - 1;
                if (st.empty())
                    rt = id;
                else {
                    if (st.top().second == 0)
                        ma[st.top().first].first = id;
                    else
                        ma[st.top().first].second = id;
                    st.top().second++;
                }
                st.emplace(id, 0);
            }
        } else {
            i++;
            st.pop();
        }
    }
    auto dfs = [&](auto&& self, ll x, ll d) -> bool {
        if (x == -1) return false;
        d += a[x];
        if (ma[x].first == -1 && ma[x].second == -1) return d == k;
        return self(self, ma[x].first, d) || self(self, ma[x].second, d);
    };
    cout << (dfs(dfs, rt, 0) ? "yes" : "no") << endl;
    return;
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    ll k;
    while (cin >> k) {
        string s;
        char c;
        ll cur = 0;
        while (cin >> c) {
            s.push_back(c);
            if (c == '(')
                cur++;
            else if (c == ')')
                cur--;
            if (cur == 0) break;
        }
        if (s.empty()) continue;
        solve(k, s);
    }
    return 0;
}