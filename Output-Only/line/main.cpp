//Challenge: Accepted
#include <bits/stdc++.h>
using namespace std;
#ifdef zisk
void debug(){cout << endl;}
template<class T, class ... U> void debug(T a, U ... b){cout << a << " ", debug(b...);}
template<class T> void pary(T l, T r) {
	while (l != r)cout << *l << " ", l++;
	cout << endl;
}
#else
#define debug(...) 0
#define pary(...) 0
#endif
#define ll long long
#define maxn 100005
#define pii pair<int, int>
#define x first
#define y second
#define ff first
#define ss second
const int inf = 1<<30;
bool vis[maxn];

struct pnt{
	int x, y, id;
	pnt(){x = y = id = 0;}
} a[maxn];

bool cmplef(const pnt &p, const pnt &q) {return p.x > q.x;}
bool cmprig(const pnt &p, const pnt &q) {return p.x < q.x;}
bool cmpup(const pnt &p, const pnt &q) {return p.y < q.y;}
bool cmpdown(const pnt &p, const pnt &q) {return p.y > q.y;}
vector<pii> solve(ifstream &in, int threshold) {
	int n;
	in >> n;
	for (int i = 0;i < n;i++) {
		in >> a[i].x >> a[i].y;	
		a[i].id = i;
		vis[i] = 0;
	}
	priority_queue<pnt, vector<pnt>, bool (*) (const pnt &, const pnt &)> lef(cmplef), rig(cmprig), up(cmpup), down(cmpdown);
	for (int i = 0;i < n;i++) {
		lef.push(a[i]);
		rig.push(a[i]);
		up.push(a[i]);
		down.push(a[i]);
	}
	vector<vector<pnt> > spi;
	vector<pnt> ru, dl; //chains

	vector<int> sl, sr, su, sd;
	while (lef.size() && rig.size() && up.size() && down.size()) {
		pnt pl = lef.top(), pr = rig.top(), pu = up.top(), pd = down.top();
		if (pl.id == pr.id && pr.id == pu.id && pu.id == pd.id) {
			ru.push_back(pl);
			vis[pl.id] = 1;
			break;
		} else if (pl.id == pu.id) {
			dl.push_back(pl);
			vis[pl.id] = 1;
		} else if (pl.id == pd.id) {
			ru.push_back(pl);
			vis[pl.id] = 1;
		} else if (pr.id == pu.id) {
			ru.push_back(pr);
			vis[pr.id] = 1;
		} else if (pr.id == pd.id) {
			dl.push_back(pr);
			vis[pr.id] = 1;
		} else {
			vis[pl.id] = 1, vis[pr.id] = 1, vis[pu.id] = 1, vis[pd.id] = 1;
			vector<pnt> sp = {pl, pu, pr, pd};
			spi.push_back(sp);
		}
		while (lef.size() && vis[lef.top().id]) lef.pop();
		while (rig.size() && vis[rig.top().id]) rig.pop();
		while (up.size() && vis[up.top().id]) up.pop();
		while (down.size() && vis[down.top().id]) down.pop();
	}
	//pary(vis, vis + n);
	for (int i = 0;i < n;i++) assert(vis[i]);
	
	sort(ru.begin(), ru.end(), [&] (pnt p, pnt q){return p.x < q.x;});
	sort(dl.begin(), dl.end(), [&] (pnt p, pnt q){return p.x < q.x;});
	debug(ru.size(), dl.size(), spi.size());
	
	vector<pii> tmp;
	
	pii cur = {0, 0};	
	int dir = 0;//direction next time, 1:horizontal, 0:vertical
	auto to = [&] (int X, int Y){
		tmp.push_back({X, Y});
		cur = {X, Y};
	};
	reverse(spi.begin(), spi.end());
	int lx;
	for (auto v:spi) {
		to(v[0].x, cur.y);
		if (v[0].y < cur.y) {
			to(cur.x, v[3].y);
			to(v[2].x, cur.y);
			to(cur.x, v[1].y);
		} else {
			to(cur.x, v[1].y);
			to(v[2].x, cur.y);
			to(cur.x, v[3].y);
		}
		lx = v[0].x;
	}
	if (spi.size()) to(lx, cur.y); //+1

	if (ru.size()) {
		if (ru[0].x < cur.x) to(ru[0].x, cur.y);
		for (int i = 0;i < ru.size();i++) {
			if (dir) to(ru[i].x, cur.y);
			else to(cur.x, ru[i].y);
			dir ^= 1;
			if (i == (int)ru.size() - 1) to(ru[i].x, ru[i].y);
		}
	}	
	if (dl.size()) {
		if (dir == 1) {
			reverse(dl.begin(), dl.end());
			if (dl[0].x > cur.x) to(dl[0].x, cur.y);
		} else {
			if (dl[0].y > cur.y) to(cur.x, dl[0].y);
		}
		dir ^= 1;
		for (int i = 0;i < dl.size();i++) {
			if (dir) to(dl[i].x, cur.y);
			else to(cur.x, dl[i].y);
			dir ^= 1;
			if (i == (int)dl.size() - 1) to(dl[i].x, dl[i].y), dir ^= 1;
		}
	}	
	
	auto online = [&] (pii a, pii b, pii c){
		if (a.x == b.x && b.x == c.x && ((b.y >= a.y && c.y >= b.y) || (b.y <= a.y && c.y <= b.y))) return 1;
		if (a.y == b.y && b.y == c.y && ((b.x >= a.x && c.x >= b.x) || (b.x <= a.x && c.x <= b.x))) return 1;
		return 0;
	};
	vector<pii> ans;	
	for (auto q:tmp) {
		if (ans.size() >= 2 && online(ans[ans.size() - 2], ans.back(), q)) {
			ans.pop_back();
		}
		ans.push_back(q);	
	}
	return ans;
}

int main() {
	srand(time(NULL));
	for (int i = 1;i <= 10;i++) {
		cout << "Testcase: " << i << endl;
		string s = "00";
		if (i == 10) s[0] = '1';
		else s[1] = char('0' + i);


		ifstream in("tests/" + s + ".in"), prvout(s + ".out.txt");	
		int best = 10000000;
		prvout >> best;
		prvout.close();
		debug("previous", best);

		vector<pii> ans = solve(in, best);
		if (ans.size() && ans.size() < best) {
			debug("new best");
			ofstream out(s + ".out.txt");
			out << ans.size() << "\n";
			debug(ans.size());
			for (auto q:ans) out << q.x << " " << q.y << "\n";
			out.close();
		}

		in.close();
	}
}
