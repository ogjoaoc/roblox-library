template <class S>
struct KMPNFA {
    int n;
    S p;
    vector<int> nb;
    explicit KMPNFA(const S& pat) : n((int)pat.size()), p(pat), nb(n + 1, 0) {
        for (int i = 1; i < n; i++) {
            nb[i + 1] = nxt(nb[i], p[i]);
        }
    }
    template <class C>
    int nxt(int state, C c) const {
        for (; state > 0; state = nb[state]) {
            if (p[state] == c) return state + 1;
        }
        return (n > 0 && p[0] == c) ? 1 : 0;
    }
    int count_matches(const S& text) const {
        if (n == 0) return 0;
        int state = 0;
        long long ans = 0;
        for (auto c : text) {
            state = nxt(state, c);
            if (state == n) {
                ans++;
                state = nb[state]; 
            }
        }
        return ans;
    }
};
