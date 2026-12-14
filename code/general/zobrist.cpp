// retorna hash pra um prefixo de um set
// hash(x podendo ser 1e9)
struct Zobrist {
    mt19937_64 rng;
    unordered_map<long long, uint64_t> mp;
    Zobrist() : rng(chrono::steady_clock::now().time_since_epoch().count()) {}
    uint64_t get(long long x) {
        auto it = mp.find(x);
        if (it != mp.end()) return it->second;
        return mp[x] = rng();
    }
    template <typename T>
    vector<uint64_t> build_set_prefix(const vector<T>& a) {
        int n = (int)a.size();
        vector<uint64_t> pref(n + 1, 0);
        unordered_set<T> seen;
        seen.reserve(n);
        for (int i = 0; i < n; i++) {
            pref[i + 1] = pref[i];
            if (seen.insert(a[i]).second) { 
                pref[i + 1] ^= get(a[i]);
            }
        }
        return pref;
    }
};
