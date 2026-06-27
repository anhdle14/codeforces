// ============================================================================
//  A tour of C++ for competitive programming.
//
//  Read this top-to-bottom; each numbered section is a self-contained function
//  demonstrating one toolset, called from main(). Run it to see the output:
//
//      make run p=playground/main
//
//  Assumes you can already program. The comments focus on *why it matters in
//  contests*, the complexity, and the foot-guns - not on basic syntax.
// ============================================================================

#include <bits/stdc++.h> // one header pulls in the entire standard library.
                         // GCC-only, but that is what Codeforces judges run.
using namespace std;     // universally done in CP; the global-namespace
                         // pollution that horrifies production code is a
                         // non-issue in a 100-line throwaway solution.

// Short aliases you will see in essentially every competitive template.
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

// A few macros that genuinely cut noise. Keep your macro set small and boring;
// clever macros cost you more in debugging than they save in typing.
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size()) // signed size avoids -Wsign-compare churn.

static void header(const string &s) { cout << "\n== " << s << " ==\n"; }

// ----------------------------------------------------------------------------
// 1. Integer types and overflow - the single most common WA in CP.
// ----------------------------------------------------------------------------
static void integers() {
  header("integers & overflow");

  // `int` is 32-bit: range ~ +/-2.1e9. The classic trap: a product of two
  // values that each fit in int but whose product does not.
  int a = 100000, b = 100000;
  // a*b is 1e10, far beyond INT_MAX. In *signed* int that is undefined behavior
  // (not a guaranteed wrap), so never rely on the result. Promote one operand:
  cout << "INT_MAX        = " << INT_MAX << "\n";
  cout << "(ll)a * b      = " << (ll)a * b << "\n"; // 1e10, correct
  // If you actually want 32-bit wraparound, use unsigned (defined, mod 2^32):
  cout << "unsigned wrap  = " << (unsigned)a * (unsigned)b << "\n";

  // `long long` is 64-bit: range ~ +/-9.2e18. Default to ll for sums/products
  // whenever inputs reach ~1e5 and up. unsigned long long buys one more bit but
  // wraps silently - use only when you truly want modular-2^64 behavior.
  cout << "LLONG_MAX = " << LLONG_MAX << "\n";

  // __int128: 128-bit integer for intermediate products up to ~1.7e38. No
  // iostream support, so print via a helper. Handy for "a*b mod m" without
  // Montgomery tricks, or overflow-proof comparisons.
  __int128 big = (__int128)LLONG_MAX * 1000;
  string digits;
  for (; big > 0; big /= 10)
    digits += char('0' + (int)(big % 10));
  reverse(all(digits));
  cout << "__int128 product:    " << digits << "\n";

  // Integer division truncates toward zero, and % follows sign of the dividend:
  cout << "-7/2 = " << -7 / 2 << ", -7%2 = " << -7 % 2 << "\n"; // -3, -1
}

// ----------------------------------------------------------------------------
// 2. Fast I/O - free speedup, mandatory for large inputs.
// ----------------------------------------------------------------------------
static void fast_io_notes() {
  header("fast I/O");

  // Put these two lines at the top of main(). They decouple C++ streams from C
  // stdio and stop cin from flushing cout before every read. On 1e6-line inputs
  // this is the difference between AC and TLE. (Done in main below.)
  //   ios::sync_with_stdio(false);
  //   cin.tie(nullptr);
  //
  // After untying, NEVER mix scanf/printf with cin/cout. Also prefer '\n' over
  // endl: endl flushes the buffer every call, which is its own TLE source.

  // Reading patterns you need:
  //   int t; cin >> t; while (t--) solve();       // multi-test-case (the norm)
  //   while (cin >> x) { ... }                    // read until EOF
  //   getline(cin, line);                         // whole line incl. spaces
  // Mixing >> and getline? Consume the trailing newline first:
  //   cin >> n; cin.ignore(); getline(cin, line);

  // stringstream: tokenize a line, or build strings without manual formatting.
  stringstream ss("3 14 159");
  int x, total = 0;
  while (ss >> x)
    total += x;
  cout << "summed a line via stringstream: " << total << "\n";
}

// ----------------------------------------------------------------------------
// 3. vector - the default container for ~everything.
// ----------------------------------------------------------------------------
static void vectors() {
  header("vector");

  vector<int> v = {5, 3, 8, 1};
  v.push_back(9);    // amortized O(1)
  v.emplace_back(2); // constructs in place; same idea, less copying

  // Iterate by value, by const-ref (no copy), or by index when you need it.
  ll s = 0;
  for (int x : v)
    s += x; // range-for: clean and conversion-warning-free
  cout << "sum = " << s << ", size = " << sz(v) << "\n";

  // 2D vector: rows x cols initialized to 0. This nested form is the standard
  // way to allocate a grid/DP table of known dimensions.
  int rows = 2, cols = 3;
  vector<vector<int>> grid(rows, vector<int>(cols, 0));
  grid[1][2] = 7;
  cout << "grid[1][2] = " << grid[1][2] << "\n";

  // reserve() when you know the final size: avoids reallocations in tight
  // loops.
  vector<int> big;
  big.reserve(1000);
}

// ----------------------------------------------------------------------------
// 4. pair, tuple, structured bindings.
// ----------------------------------------------------------------------------
static void pairs_tuples() {
  header("pair / tuple / structured bindings");

  // pair is the go-to for "two things together": edges (w, v), coordinates,
  // etc. It is comparable lexicographically out of the box, which makes sorting
  // and set/map keys trivial.
  pii p = {2, 9};
  auto [x, y] = p; // structured binding: unpack cleanly
  cout << "pair: " << x << ", " << y << "\n";

  // tuple for 3+ fields; tie/structured-bindings to unpack.
  tuple<int, string, ld> t{1, "edge", 2.5L};
  auto [id, name, w] = t;
  cout << "tuple: " << id << " " << name << " " << w << "\n";

  // Sorting a vector<pair> sorts by .first then .second - extremely common.
  vector<pii> es = {{3, 1}, {1, 5}, {1, 2}};
  sort(all(es));
  cout << "sorted pairs:";
  for (auto [a, b] : es)
    cout << " (" << a << "," << b << ")";
  cout << "\n";
}

// ----------------------------------------------------------------------------
// 5. Sorting and custom comparators.
// ----------------------------------------------------------------------------
static void sorting() {
  header("sorting & comparators");

  vector<int> v = {5, 2, 9, 1, 7};
  sort(all(v));                 // ascending, O(n log n)
  sort(all(v), greater<int>()); // descending

  // Custom order via lambda. The comparator must be a strict-weak-ordering:
  // return true iff a should come *before* b. Sort by absolute value here.
  vector<int> w = {-4, 1, -1, 3, -2};
  sort(all(w), [](int a, int b) { return abs(a) < abs(b); });
  cout << "by |x|:";
  for (int x : w)
    cout << " " << x;
  cout << "\n";

  // stable_sort preserves the relative order of equal elements (matters when a
  // prior sort established a meaningful tie-break). sort() does not guarantee
  // it.

  // Sort indices instead of data when you must remember original positions:
  vector<int> a = {50, 10, 40};
  vector<int> idx(a.size());
  iota(all(idx), 0); // fill 0,1,2,...
  sort(all(idx), [&](int i, int j) { return a[i] < a[j]; });
  cout << "argsort:";
  for (int i : idx)
    cout << " " << i; // 1 2 0
  cout << "\n";
}

// ----------------------------------------------------------------------------
// 6. Binary search on sorted ranges.
// ----------------------------------------------------------------------------
static void binary_search_tools() {
  header("binary search");

  vector<int> v = {1, 3, 3, 5, 8, 8, 9}; // must be sorted

  // lower_bound: first element >= x.  upper_bound: first element > x.
  // Subtract begin() to get an index. The gap between them is the count of x.
  int x = 8;
  int lo = int(lower_bound(all(v), x) - v.begin());
  int hi = int(upper_bound(all(v), x) - v.begin());
  cout << "value " << x << " occupies [" << lo << ", " << hi
       << "), count = " << hi - lo << "\n";

  // binary_search returns just a bool (present or not).
  cout << "has 5? " << binary_search(all(v), 5) << "\n";

  // The deeper skill is "binary search on the answer": when a predicate is
  // monotonic (false...false,true...true), binary-search the boundary. That
  // turns many optimization problems into O(log range) checks.
}

// ----------------------------------------------------------------------------
// 7. Associative containers: set / map and their hashed cousins.
// ----------------------------------------------------------------------------
static void associative() {
  header("set / map");

  // set: sorted, unique keys, O(log n) ops, supports order queries via
  // lower_bound. multiset allows duplicates. Use when you need the min/max or
  // "nearest" element while inserting/erasing.
  set<int> s = {5, 1, 3};
  s.insert(3); // no-op, already present
  cout << "min = " << *s.begin() << ", max = " << *s.rbegin() << "\n";
  auto it = s.lower_bound(2); // first >= 2
  cout << "first >= 2 is " << *it << "\n";
  // To erase ONE element from a multiset, erase by iterator (erase(value)
  // removes ALL copies): ms.erase(ms.find(value));

  // map: sorted key->value. operator[] inserts a default (0 for int) on a
  // missing key - convenient for frequency counts.
  map<string, int> freq;
  for (string word : {"a", "b", "a", "a", "b"})
    freq[word]++;
  for (auto &[k, c] : freq)
    cout << k << ":" << c << " ";
  cout << "\n";

  // unordered_map: average O(1), but plain int keys are vulnerable to
  // anti-hash test cases that force O(n) collisions (a known Codeforces hack).
  // Fixes: add a random salt to your hash, or just use map if n is small.
  unordered_map<ll, int> um;
  um.reserve(1 << 10); // pre-size to cut rehashing
  um[42] = 1;
  cout << "um[42] = " << um[42] << "\n";
}

// ----------------------------------------------------------------------------
// 8. Container adaptors: stack, queue, deque, priority_queue.
// ----------------------------------------------------------------------------
static void adaptors() {
  header("stack / queue / priority_queue");

  stack<int> st;
  st.push(1);
  st.push(2); // LIFO: DFS, monotonic stack
  queue<int> q;
  q.push(1);
  q.push(2); // FIFO: BFS
  cout << "stack top " << st.top() << ", queue front " << q.front() << "\n";

  // deque: push/pop at both ends in O(1). Backs sliding-window and 0-1 BFS.
  deque<int> dq;
  dq.push_front(1);
  dq.push_back(2);
  cout << "deque ends: " << dq.front() << " " << dq.back() << "\n";

  // priority_queue is a MAX-heap by default. For a MIN-heap, the idiomatic
  // trick is to flip the comparator with greater<> - the bread and butter of
  // Dijkstra.
  priority_queue<int> maxh;
  priority_queue<int, vector<int>, greater<int>> minh;
  for (int x : {4, 1, 7}) {
    maxh.push(x);
    minh.push(x);
  }
  cout << "max-heap top " << maxh.top() << ", min-heap top " << minh.top()
       << "\n";
}

// ----------------------------------------------------------------------------
// 9. <algorithm> / <numeric> - the standard-library leverage.
// ----------------------------------------------------------------------------
static void algorithms() {
  header("algorithm & numeric");

  vector<int> v = {4, 1, 4, 2, 4, 3};

  cout << "sum      = " << accumulate(all(v), 0LL) << "\n"; // 0LL -> ll accum
  cout << "max elem = " << *max_element(all(v)) << "\n";
  cout << "count 4  = " << count(all(v), 4) << "\n";
  cout << "gcd/lcm  = " << gcd(12, 18) << " / " << lcm(4, 6) << "\n";
  cout << "clamp 15 to [0,10] = " << clamp(15, 0, 10) << "\n";

  // Deduplicate a sorted vector: sort, then unique+erase. unique only removes
  // *consecutive* duplicates, so the sort is required first.
  vector<int> u = v;
  sort(all(u));
  u.erase(unique(all(u)), u.end());
  cout << "distinct:";
  for (int x : u)
    cout << " " << x;
  cout << "\n";

  // next_permutation walks lexicographic permutations in place; loop while it
  // returns true to enumerate all n! of them (only feasible for tiny n).
  vector<int> perm = {1, 2, 3};
  int cnt = 0;
  do {
    ++cnt;
  } while (next_permutation(all(perm)));
  cout << "permutations of 3 = " << cnt << "\n";

  // partial_sum builds prefix sums; combined with lower_bound it answers range
  // and "first prefix exceeding X" queries in O(log n).
  vector<ll> pre(v.size());
  partial_sum(all(v), pre.begin());
  cout << "prefix sums:";
  for (ll x : pre)
    cout << " " << x;
  cout << "\n";
}

// ----------------------------------------------------------------------------
// 10. Strings and conversions.
// ----------------------------------------------------------------------------
static void strings() {
  header("strings");

  string s = "competitive";
  cout << "len " << s.size() << ", substr(0,4) = " << s.substr(0, 4) << "\n";
  s += "!"; // append in O(1) amortized
  // string is a vector<char> with extras: indexable, sortable, comparable.

  // Numeric <-> string conversions. stoi/stoll parse, to_string formats.
  int n = stoi("12345");
  ll big = stoll("9000000000");
  cout << "parsed " << n << " and " << big << ", back: " << to_string(n)
       << "\n";

  // Char arithmetic: digits and letters are contiguous in ASCII.
  cout << "'7'-'0' = " << ('7' - '0') << ", 'c'-'a' = " << ('c' - 'a') << "\n";
}

// ----------------------------------------------------------------------------
// 11. Bit manipulation.
// ----------------------------------------------------------------------------
static void bits() {
  header("bit tricks");

  unsigned x = 0b101100;                                   // 44
  cout << "popcount = " << __builtin_popcount(x) << "\n";  // set bits: 3
  cout << "trailing zeros = " << __builtin_ctz(x) << "\n"; // 2
  // __builtin_clz (leading zeros) -> floor(log2) = 31 - clz(x) for 32-bit.
  // Use the ...ll variants for 64-bit values.

  // Common masks. Note operator precedence: parenthesize shifts vs &/|.
  int k = 3;
  cout << "set bit k:   " << (x | (1u << k)) << "\n";
  cout << "test bit k:  " << ((x >> k) & 1u) << "\n";
  cout << "lowest set:  " << (x & (~x + 1)) << "\n"; // isolate lowest 1-bit

  // Enumerate every subset of an n-bit mask - the core of bitmask DP (n <=
  // ~20):
  int mask = 0b110, subsets = 0;
  for (int sub = mask;; sub = (sub - 1) & mask) {
    ++subsets;
    if (sub == 0)
      break;
  }
  cout << "subsets of 110 = " << subsets << "\n"; // 4

  // bitset: fixed-size bit array with whole-word ops; great for /64 speedups
  // (e.g. reachability, sieve, knapsack feasibility).
  bitset<8> bs(x);
  cout << "bitset = " << bs << ", count = " << bs.count() << "\n";
}

// ----------------------------------------------------------------------------
// 12. Lambdas, recursion, and a note on complexity.
// ----------------------------------------------------------------------------
static void lambdas_recursion() {
  header("lambdas & recursion");

  // Lambdas capture local state, which keeps DFS/comparators next to where they
  // are used. [&] captures everything by reference (typical inside one
  // function);
  // [=] by value. Mind dangling references if a lambda outlives its captures.
  int base = 10;
  auto add = [&](int d) { return base + d; };
  cout << "lambda: " << add(5) << "\n";

  // Recursive lambda, C++23 style ("deducing this"): the lambda names itself
  // via an explicit object parameter, no std::function overhead. Compiles here
  // because the Makefile targets gnu++23.
  auto fib = [](this auto &&self, int n) -> ll {
    return n < 2 ? n : self(n - 1) + self(n - 2);
  };
  cout << "fib(10) = " << fib(10) << "\n";

  // Complexity budget rule of thumb: ~1e8 simple operations per second on CF.
  //   n <= 10        -> O(n!), O(2^n * n)
  //   n <= 20-24     -> O(2^n)
  //   n <= 500       -> O(n^3)
  //   n <= 5000      -> O(n^2)
  //   n <= 1e5-1e6   -> O(n log n) or O(n)
  //   n >= 1e9       -> O(log n) / formula
}

// ----------------------------------------------------------------------------
// 13. Modular arithmetic - ubiquitous in counting problems.
// ----------------------------------------------------------------------------
static const ll MOD = 1'000'000'007; // a common prime modulus

// Fast exponentiation: a^e mod MOD in O(log e). Also gives modular inverse for
// a prime MOD as pw(a, MOD-2) (Fermat's little theorem).
static ll pw(ll a, ll e, ll m = MOD) {
  a %= m;
  ll r = 1;
  while (e > 0) {
    if (e & 1)
      r = r * a % m;
    a = a * a % m;
    e >>= 1;
  }
  return r;
}

static void modular() {
  header("modular arithmetic");
  cout << "2^10 mod p      = " << pw(2, 10) << "\n";
  cout << "inverse of 2    = " << pw(2, MOD - 2) << "\n"; // (p+1)/2
  // Always reduce after every +,-,* in a chain. After subtraction, add MOD to
  // avoid negatives:  (x - y % MOD + MOD) % MOD.
}

// ----------------------------------------------------------------------------
// main: the harness. Note the fast-I/O setup and the multi-test-case skeleton
// (commented) you will paste into nearly every real solution.
// ----------------------------------------------------------------------------
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  // Typical solution shape:
  //   int t; cin >> t;            // number of test cases
  //   while (t--) solve();        // solve() reads one case and prints its
  //   answer

  integers();
  fast_io_notes();
  vectors();
  pairs_tuples();
  sorting();
  binary_search_tools();
  associative();
  adaptors();
  algorithms();
  strings();
  bits();
  lambdas_recursion();
  modular();
  return 0;
}
