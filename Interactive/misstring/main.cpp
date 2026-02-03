//Challenge: Accepted
#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;
#ifdef zisk
void debug(){cout << endl;}
template<class T, class ... U> void debug(T a, U ... b){cout << a << " ", debug(b...);}
template<class T> void pary(T l, T r) {
	while (l != r) cout << *l << " ", l++;
	cout << endl;
}
#else
#define debug(...) 0
#define pary(...) 0
#endif
#define ll long long
#define maxn 100005
#define pii pair<int, int>
#define ff first
#define ss second
#define io ios_base::sync_with_stdio(0);cin.tie(0);
#define iter(v) v.begin(),v.end()
#define SZ(v) (int)v.size()
#define pb emplace_back
bool frac_lt(pair<int, int> a, pair<int, int> b) { // if fraction a < b
    return a.ff * b.ss <= a.ss * b.ff;
}
bool poss(int n, int m) { // if matrix (n * m) is possible
    if (m > 10) { //prevent overflow
        return n >= 0;
    }
    return (n >= 0) && (m >= 0) && ((n>>m) == 0);
}

double test(int n, int m, vector<pair<int, int>> &blocks) {
    vector<pair<int, int>> greedy;
    int greedy_count = 0;
    pair<int, int> cur = {n, m};
    while (cur.ss != 0 && cur.ff != 0) {
        //debug(cur.ff, cur.ss); 
        for (auto block : blocks) {
            //debug("check", block.ff, block.ss, poss(cur.ff - block.ff, cur.ss - block.ss));
            if (frac_lt(cur, block) && poss(cur.ff - block.ff, cur.ss - block.ss)) {
                greedy.push_back(block);
                auto [bn, bm] = block;
                greedy_count += (bm-1) * bn + 2 * (bn - (1<<(bm-1))) - 1;
                cur.ff -= block.ff;
                cur.ss -= block.ss;
                break;
            }
        }
    }
    for (auto [bn, bm]:greedy) cout << bn << " " << bm << endl;
    int limit = 2 * n * ceil(log2(double(n) / m));
    if (greedy_count < limit) return 1.0;
    else return pow(double(limit) / greedy_count, 3);
}
int main() {
	io;
    vector<pair<int, int>> blocks; // possible values of (n, m)
    for (int i = 1;i <= 10;i++) {
        for (int j = max((1<<(i-1)), 1);j < (1<<i);j++) {
            blocks.push_back({j, i});
        }
    }
    double score = 1.0;
    for (int testm = 5; testm < 50;testm++) {
        for (int testn = 4 * testm + 1;testn < 200 && (testn>>testm) == 0;testn++) {
            double res = test(testn, testm, blocks);
            if (res < 1.0) debug(testn, testm, res);
            score = min(score, res); 
        }
    }
    cout << "Final score: " << score << endl;
}
