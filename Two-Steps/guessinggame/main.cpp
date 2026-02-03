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

// This part is for local testing.
int secret_ans;
vector<int> perm, A_;
void init() {
    srand(time(NULL));
    int N = 100000;
    A_.resize(N);
    secret_ans = 0;
    A_[secret_ans] = 1;
    //for (int i = 0;i < N;i++) perm.push_back(i);
    //random_shuffle(perm.begin(), perm.end());
    for (int i = 0;i < N-32;i++) perm.push_back(i+32);
    for (int i = 1;i < 32;i++) perm.push_back(i);
    for (int i = 0;i < N;i++) {
        if (perm[i] == secret_ans) {
            swap(perm[i], perm[N-1]);
            break;
        }
    }
}
int counter = 0;
int interact() {
#ifdef zisk   
    return perm[counter++];
#else
    int x;
    cin >> x;
    return x;
#endif
}
void output(int x, int val) {
#ifdef zisk
    A_[x] = val;
#else
    cout << val << endl;
#endif
}
const int K = 7;
void Anna(int n) {
    // assume n = 100000
    cout << K << endl;
    int t = n - 32;
    int sum = 0;
    vector<int> vis(n, 0), rel(n), tree(32);
    for (int i = 0;i < t;i++) {
        int x = interact();
        vis[x] = 1;
        output(x, K);
        sum = (sum + x) % (n/2);
    }
    int pos = 0;
    for (int i = 0;i < n;i++) {
        if (!vis[i]) rel[i] = pos++;
    }
    for (int i = t;i < n-1;i++) {
        int x = interact();
        for (int l = 4;l >= 0;l--) {
            // tree is indexed from 1, 2~3, 4~7, etc.
            // climbing up the tree is equal to looking at the first bits of rel[x]
            int node = (1<<l) + (rel[x]>>(5-l));
            if (tree[node]) {
                continue;
            } else {
                tree[node] = x+1;
                if (l == 4) { //special case, encode sum
                    int bit = (sum>>(rel[x]/2)) & 1;
                    output(x, bit+1);
                    debug(x, node, bit+1);
                } else {
                    output(x, 5-l+1);
                    debug(x, node, 5-l+1);
                }
                break;
            }
        }
    }
    pary(tree.begin(), tree.end());
}
void Bruno(int n) {
    vector<int> A(n);
#ifdef zisk
    A = A_;
#else
    for (int i = 0;i < n;i++) cin >> A[i];
#endif
    int sum = 0;
    int msg = 0, tree_ind = 0, ones = 0;

    vector<int> tree(32, -1);
    int s1 = -1, s2 = -1;
    for (int i = 0;i < n;i++) {
        A[i] = A[i] - 1;
        if (A[i] == K-1) sum = (sum + i) % (n/2); 
        else {
            if (A[i] <= 1) {
                msg += (1<<ones) * A[i];
                ones++;
            }
            int layer = max(1, A[i]);  
            int idx = (tree_ind>>layer) + (1<<(5-layer));
            debug(i, tree_ind, layer, idx);
            if (tree[idx] != -1) {
                s1 = tree[idx];
                s2 = i;
            }
            tree[idx] = i;
            tree_ind++;
        }
    }
    if (tree_ind < 32) {
        debug("not in tree", sum, msg);
        int diff = sum - msg;
        s1 = (diff + n/2 + n) % n, s2 = (diff + n) % n;
    }
    cout << s1 << " " << s2 << endl;
}
int main() {
	io;
#ifdef zisk
    init();
#endif
    int P, n;
    cin >> P >> n;
    assert(n == 100000);
    if (P == 1) {
        Anna(n);
#ifdef zisk
        Bruno(n);
#endif
    } else {
        Bruno(n);
    }
}
