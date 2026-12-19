template <class S>
struct KMPNFA {
    int N;
    S p;
    vector<int> nei;
    explicit KMPNFA(const S& pat) : N((int)size(pat)), p(pat), nei(N + 1, 0) {
        for (int i = 1; i < N; i++) {
            nei[i + 1] = nxt(nei[i], p[i]);
        }
    }
    template <class C>
    int nxt(int state, C c) const {
        for (; state > 0; state = nei[state]) {
            if (p[state] == c) return state + 1;
        }
        return (N > 0 && p[0] == c) ? 1 : 0;
    }
    int matches(const S& text) {
        if (N == 0) return 0;
        int state = 0, occ = 0;
        for (auto c : text) {
            state = nxt(state, c);
            if (state == N) {
                occ++;
                state = nei[state]; 
            }
        }
        return occ;
    }
};
