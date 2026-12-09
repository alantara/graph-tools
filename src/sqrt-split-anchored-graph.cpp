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
	}

	// Compute M (The splittance of a graph)
	vii deg;
	for(int u = 0; u < n; u++){
		deg.push_back(ii(adj[u].size(), u));
	}
	sort(all(deg), greater<ii>());
	int md = 0;
	for(int i = 0; i < n; i++){
		auto [d, ind] = deg[i];
		if(d >= i-1+1) md = i; //indexing +1
	}
	
	// Find Q, S and U
	vi Q, S;
	for(int i = 0; i < n; i++){
		auto [d, ind] = deg[i];
		if(i <= md) Q.push_back(ind);
		else S.push_back(ind);
	}
	vi U, nU;
	for(auto u: Q){
		if((int)adj[u].size() == n-1) U.push_back(u);
		else nU.push_back(u);
	}
	
	// Add matching to new graph
	int Ms = S.size();
	vi M(n);
	for(int i = 0; i < Ms; i++){
		newAdj[S[i]].push_back(U[i]);
		newAdj[U[i]].push_back(S[i]);
		M[S[i]] = U[i];
		M[U[i]] = S[i];
	}

	// Create clique (modified version)
	vi T;
	for(int i = Ms; i < (int)U.size(); i++) T.push_back(U[i]);
	for(auto u: nU) T.push_back(u);
	for(int u = 0; u < (int)T.size(); u++){
		for(int v = u+1; v < (int)T.size(); v++){
			newAdj[T[u]].push_back(T[v]);
			newAdj[T[v]].push_back(T[u]);
		}
	}
	
	for(auto u: S){
		for(auto v: adj[u]){
			if(v == M[u]) continue;
			newAdj[M[u]].push_back(v);
			newAdj[v].push_back(M[u]);
		}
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

