#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
template <class T> using vec = vector<T>;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) ((int)(x).size())
#define rep(i, n) for (int i = 0; i < (int)(n); ++i)
#define repn(i, a, b) for (int i = (int)(a); i < (int)(b); ++i)

// Local-only debug printing. The Makefile compiles with -DLOCAL to enable it;
// on the judge it expands to nothing and costs nothing.
#ifdef LOCAL
template <class T> void _print(const T &x) { cerr << x; }
template <class A, class B> void _print(const pair<A, B> &p) {
  cerr << '(';
  _print(p.first);
  cerr << ", ";
  _print(p.second);
  cerr << ')';
}
template <class T> void _print(const vector<T> &v) {
  cerr << '{';
  bool f = true;
  for (const auto &e : v) {
    if (!f)
      cerr << ", ";
    f = false;
    _print(e);
  }
  cerr << '}';
}
void _dbg() { cerr << '\n'; }
template <class H, class... T> void _dbg(const H &h, const T &...t) {
  _print(h);
  if (sizeof...(t))
    cerr << ", ";
  _dbg(t...);
}
#define dbg(...) (cerr << "[" << #__VA_ARGS__ << "] = ", _dbg(__VA_ARGS__))
#else
#define dbg(...) ((void)0)
#endif

void solve() {}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;          // uncomment for multi-test-case problems
  while (t--)
    solve();
  return 0;
}
