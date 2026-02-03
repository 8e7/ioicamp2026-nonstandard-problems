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
void check_monotone(ifstream &in) {
    int n;
    in >> n;
    cout << n << endl;
    vector<pair<int, int>> v(n);
    for (int i = 0;i < n;i++) {
        in >> v[i].ff >> v[i].ss; 
    }
    sort(v.begin(), v.end());
    bool inc = 1, dec = 1;
    for (int i = 1;i < n;i++) {
        if (v[i].ss > v[i-1].ss) dec = 0;
        if (v[i].ss < v[i-1].ss) inc = 0;
    }
    if (inc) cout << "Increasing\n";
    if (dec) cout << "Decreasing\n";
}
void skewer(ifstream &in, ofstream &out) {
    int n;
    in >> n;
    vector<pair<int, int>> v(n);
    for (int i = 0;i < n;i++) {
        in >> v[i].ff >> v[i].ss; 
    }
    sort(v.begin(), v.end());
    int bottom = 0, top = 120;
    vector<pii> ans;
    for (int i = 0;i < n;i++) {
        if (i % 2 == 0) {
            ans.push_back(make_pair(v[i].ff, bottom));
            ans.push_back(make_pair(v[i].ff, top));
        } else {
            ans.push_back(make_pair(v[i].ff, top));
            ans.push_back(make_pair(v[i].ff, bottom));
        }
    }
    out << ans.size() << "\n";
    for (auto [x, y]:ans) out << x << " " << y << "\n";
}
int main() {
	srand(time(NULL));
	for (int i = 1;i <= 10;i++) {
		cout << "Testcase: " << i << endl;
		string s = "00";
		if (i == 10) s[0] = '1';
		else s[1] = char('0' + i);

		ifstream in("tests/" + s + ".in");	
		ofstream out(s + ".out.txt");
        skewer(in, out);
		in.close();
        out.close();
	}
}
