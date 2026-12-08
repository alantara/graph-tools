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
		cout << "Creates \nUsage: \n";
		return -1;
	}
	int x = atoi(argv[1]);
	if(x <= 0){
		cout << "x [1, +inf]\nUsage: \n";
		return -1;
	}
	mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
	int random = uniform_int_distribution<int>(0, 1)(rng);

	vi gmap(x);
	for(int i = 0; i < x; i++) gmap[i] = i;
	shuffle(all(gmap), rng);
	shuffle(all(edges), rng);
}

