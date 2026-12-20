// O(N + M) — Circuito Euleriano (grafo bidirecional / nao direcionado).
//
// Adaptacao para CAMINHO euleriano (passar por todas as arestas sem voltar):
//   - Bidirecional: aceita 0 impares (circuito) ou exatamente 2 impares (caminho).
//     Se houver 2 impares, comece em um deles; remova a checagem `deg % 2 != 0`
//     (ou valide `odd == 0 || odd == 2`).
//
// Adaptacao para DAG / grafo direcionado:
//   - Guarde so saida em adj (`add_edge(u, v)` sem espelho em `v`) e dispense `used`.
//   - Circuito: `in_deg[i] == out_deg[i]` para todos.
//   - Caminho / DAG: `out_deg[start] - in_deg[start] == 1`, `in_deg[end] - out_deg[end] == 1`,
//     demais com `diff == 0` (em DAG com m > 0 nao ha circuito, so caminho).
// testado no CSES
struct Hierholzer {
    int N, M = 0;
    vector<vector<pair<int, int>>> adj;
    Hierholzer(int N = 0) : N(N), adj(N) {}
    void add_edge(int u, int v) {
        adj[u].push_back({v, M});
        adj[v].push_back({u, M});
        M++;
    }
    vector<int> solve(int start) {
        if (M == 0) return {start};
        for (int i = 0; i < N; i++) {
            if (size(adj[i]) % 2 != 0) return {};
        }
        vector<bool> used(M, false);
        vector<int> path;
        auto dfs = [&](auto &&dfs, int u) -> void {
            while (!empty(adj[u])) {
                auto [v, id] = adj[u].back();
                adj[u].pop_back();
                if (used[id]) continue;
                used[id] = true;
                dfs(dfs, v);
            }
            path.push_back(u);
        };
        dfs(dfs, start);
        if (size(path) != M + 1) return {};
        reverse(all(path));
        return path;
    }
};
