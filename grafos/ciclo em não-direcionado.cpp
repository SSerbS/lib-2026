bool dfs(int u) {
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 0) {
            parent[v] = u;
            if (dfs(v)) return true;
        } else if (state[v] == 1) {
            // Aresta de retorno encontrada (u aponta para v, que já está no caminho atual)
            cycle_end = u;
            cycle_start = v;
            return true;
        }
    }
    state[u] = 2;
    return false;
}
