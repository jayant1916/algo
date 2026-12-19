const int B = 20;
const int root = 0; // change root as required 
vector up(n, vector<int>(20, root));
vector<int> d(n);
function<void(int, int)> dfs = [&](int u, int p) {
	for (auto& v : adj[u]) {
		if (v != p) {
			up[v][0] = u;
			d[v] = d[u] + 1;
			for (int i = 1; i < B; i++) {
				up[v][i] = up[up[v][i - 1]][i - 1];
			}
			dfs(v, u);
		}
	}
};

function<int(int, int)> lca = [&](int u, int v) {
	if (d[u] < d[v]) swap(u, v);
	int k = d[u] - d[v];
	for (int i = B - 1; i >= 0; i--) {
		if (k >> i & 1) u = up[u][i];
	}
	if (u == v) return u;
	for (int i = B - 1; i >= 0; i--) {
		if (up[u][i] != up[v][i]) {
			u = up[u][i];
			v = up[v][i];
		}
	}
	return up[u][0];
};