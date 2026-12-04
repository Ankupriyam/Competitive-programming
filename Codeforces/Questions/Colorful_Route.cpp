#include <bits/stdc++.h>
using namespace std;
template <class T>
using pq = priority_queue<T>;
template <class T>
using pqg = priority_queue<T, vector<T>, greater<T>>;
#define lb lower_bound
#define ub upper_bound
#define pii pair<int, int>
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define ll long long
#define endlf "\n" << flush;
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define popcount(n) __builtin_popcountll(n)
#define MSB(n) (63 - __builtin_clzll(n))
#define LSB(n) __builtin_ctzll(n)
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define pb push_back /*Display gcd ncr lcm sieve firstnprime isprime  */
const ll MOD = 1000000007;
const ll M = 998244353;
#define PI 3.1415926535897932384626433832795
void solve()
{
    ll n, m;
    cin >> n >> m;

    vector<vector<vector<ll>>> adj(n);

    for (int i = 0; i < m; i++)
    {
        ll u, v, c;
        cin >> u >> v >> c;
        u--;
        v--;
        adj[u].pb({v, c});
    }

    queue<vector<ll>> pq;
    pq.push({0, -1});

    set<ll> st;

    ll ans = 0;

    while (pq.size())
    {
        ll len = pq.size();

        while (len--)
        {
            auto it = pq.front();
            pq.pop();

            if (it[0] == n - 1)
            {
                cout << ans << '\n';
                return;
            }

            for (auto x : adj[it[0]])
            {
                if (x[1] != it[1])
                {
                    ll key = it[0] * 1000000001LL + x[1];

                    if (st.find(key) == st.end())
                    {
                        st.insert(key);
                        pq.push({x[0], x[1]});
                    }
                }
            }
        }

        ans++;
    }

    cout << -1 << '\n';
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // precompute(); /*when ncrmod*/
    // int t;
    // cin >> t;
    // while (t--)
    // {
    solve();
    //     cout << '\n';
    // }
    return 0;
}