#define lg2ll(x) (63 - __builtin_clzll(x))
#define lg2(x) (31 - __builtin_clz(x))
 
struct SparseTable {
    vector<vector<int>> v;
    int n, k;
 
    SparseTable(vector<int> &a){
        n = a.size();
        k = lg2(n)+1;
        
        v.resize(k+1, vector<int>(n+1));
        copy(all(a), v[0].begin());
 
        for (int i=1; i<=k; i++){
            for (int j=0; j + (1 << i) <= n; j++){
                v[i][j] = gcd(v[i-1][j], v[i-1][j+(1 << (i-1))]);
            }
        }
    }
 
    int query(int l, int r){
        int tam = r-l+1;
        int p = lg2(tam);
 
        return gcd(v[p][l], v[p][r-(1 << p)+1]);
    }
};
