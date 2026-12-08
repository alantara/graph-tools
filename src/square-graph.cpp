#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
typedef pair<int, int> ii;
typedef vector<int> vi;
typedef vector<vi> vvi;
typedef vector<ii> vii;
typedef vector<vii> vvii;

signed main() {
	int n, m; cin >> n >> m;
	vvi adj(n), newAdj(n);
	for(int i = 0; i < m; i++){
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
		newAdj[u].push_back(v);
		newAdj[v].push_back(u);
	}
	for(int u = 0; u < n; u++){
		for(auto v: adj[u]){
			for(auto k: adj[v]){
				newAdj[u].push_back(k);
			}
		}
	}
	for(int u = 0; u < n; u++){
		sort(all(newAdj[u]));
		newAdj[u].erase(unique(all(newAdj[u])), newAdj[u].end());
		erase(newAdj[u], u);
	}

	vii edges;
	for(int u = 0; u < n; u++){
		for(auto v: newAdj[u]){
			int mn = min(u, v), mx = max(u, v);
			edges.push_back(ii(mn, mx));
		}
	}
	sort(all(edges));
	edges.erase(unique(all(edges)), edges.end());
	
	cout << n << " " << edges.size() << "\n";
	for(auto [u, v]: edges){
		cout << u << " " << v << "\n";
	}
}

