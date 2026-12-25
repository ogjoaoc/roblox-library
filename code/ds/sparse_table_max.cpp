struct SparseTable {
    vector<int> a;
    vector<vector<int>> idx;
    SparseTableMax(const vector<int>& arr) : a(arr) {
        int n = a.size(), K = __lg(n) + 1;
        idx.assign(K, vector<int>(n));
        iota(idx[0].begin(), idx[0].end(), 0);
        for (int i = 1; i < K; i++)
            for (int j = 0; j + (1 << i) <= n; j++) {
                int l = idx[i - 1][j], r = idx[i - 1][j + (1 << (i - 1))];
                idx[i][j] = (a[l] >= a[r]) ? l : r;
            }
    }
    pair<int, int> query(int l, int r) const {
        int p = __lg(r - l + 1);
        int x = idx[p][l], y = idx[p][r - (1 << p) + 1];
        int best = (a[x] >= a[y]) ? x : y;
        return {a[best], best};
    }
};
