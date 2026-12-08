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

signed main(signed argc, char* argv[]) {
	if(argc != 3){
		cout << "Creates split-anchored graph\nUsage: create-split-anchored [|Q|] [|S|]\n";
		return -1;
	}
	int qn = atoi(argv[1]), sn = atoi(argv[2]);
	if(qn <= 0 || sn < 0){
		cout << "|Q| [1, +inf], |S| [0, +inf]\nUsage: create-split-anchored [|Q|] [|S|]\n";
		return -1;
	}
	if(qn < sn){
		cout << "|Q| >= |S|\nUsage: create-split-anchored [|Q|] [|S|]\n";
		return -1;
	}
	mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
	
	vii edges;
	for(int u = 0; u < qn; u++){
		for(int v = u+1; v < qn; v++){
			edges.push_back(ii(u, v));
		}
	}
	int anch_size = uniform_int_distribution<int>(sn, qn)(rng);
	vi q;
	for(int u = 0; u < qn; u++) q.push_back(u);
	shuffle(all(q), rng);
	for(int i = 0; i < anch_size; i++){
		int u = q[i];
		for(int v = 0; v < sn; v++){
			edges.push_back(ii(u, v+qn));
		}
	}
	for(int i = anch_size; i < qn; i++){
		int u = q[i];
		for(int v = 0; v < sn; v++){
			int has = uniform_int_distribution<int>(0, 1)(rng);
			if(has) edges.push_back(ii(u, v+qn));
		}
	}

	vi gmap(qn+sn);
	for(int i = 0; i < qn+sn; i++) gmap[i] = i;
	shuffle(all(gmap), rng);
	shuffle(all(edges), rng);

	cout << qn+sn << " " << edges.size() << "\n";
	for(auto [u, v]: edges) cout << gmap[u] << " " << gmap[v] << "\n";
}

