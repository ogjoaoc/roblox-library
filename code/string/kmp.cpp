vector<int> prefix_function(const string& P) {
    int M = size(P);
    vector<int> lps(M, 0);
    for (int i = 1, j = 0; i < M; i++) {
        while (j > 0 && P[j] != P[i]) j = lps[j - 1];
        if (P[i] == P[j]) j++;
        lps[i] = j;
    }
    return lps;
}

vector<int> kmp(const string& T, const string& P) {
    int N = size(T), N = size(P);
    vector<int> lps = prefix_function(P);
    vector<int> matches; 
    for (int i = 0, j = 0; i < N; i++) {
        while (j > 0 && T[i] != P[j]) j = lps[j - 1];
        if (T[i] == P[j]) j++;
        if (j == M) {
            matches.push_back(i - M + 1);
            j = lps[j - 1]; // pra permitir ocorrências sobrepostas
        }
    }
    return matches;
}
