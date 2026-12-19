struct KMPDFA {
    static constexpr int A = 26;
    int N;
    vector<int> nei;
    vector<array<int, A>> dfa;
    KMPDFA(const string &pat) : N((int)size(pat)), nei(N + 1, 0), dfa(N + 1) {
        for (auto &row : dfa) row.fill(0);
        if (N == 0) return;
        dfa[0][pat[0] - 'a'] = 1;
        for (int i = 1; i <= N; i++) {
            int fallback = nei[i];
            for (int c = 0; c < A; c++) {
                if (i < N && (pat[i] - 'a') == c) {
                    dfa[i][c] = i + 1;
                    nei[i + 1] = dfa[fallback][c];
                } else {
                    dfa[i][c] = dfa[fallback][c];
                }
            }
        }
    }
    int matches(const string &text) {
        if (N == 0) return 0;
        int state = 0, occ = 0;
        for (char c : text) {
            state = dfa[state][c - 'a'];
            occ += (state == N);
        }
        return occ;
    }
};
