#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <set>
#include <climits>
#include <fstream>
using namespace std;

const vector<string> NODE_NAMES = {"a", "b", "c", "d", "e", "f"};

void export_adj_matrix_named(const vector<vector<int>>& adj, const string& filename) {
    ofstream fout(filename);
    int n = adj.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) // Only check upper triangle to avoid duplicates
            if (adj[i][j] > 0) {
                string ni = (i < (int)NODE_NAMES.size() ? NODE_NAMES[i] : to_string(i));
                string nj = (j < (int)NODE_NAMES.size() ? NODE_NAMES[j] : to_string(j));
                fout << ni << "," << nj << "," << adj[i][j] << "\n";
            }
    fout.close();
}

void export_tree_edges(const vector<vector<int>>& tree, const string& filename) {
    ofstream fout(filename);
    int n = tree.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (tree[i][j] > 0)
                fout << i << "," << j << "," << tree[i][j] << "\n";
    fout.close();
}

void export_tree_edges_named(const vector<vector<int>>& tree, const string& filename) {
    ofstream fout(filename);
    int n = tree.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (tree[i][j] > 0) {
                string ni = (i < (int)NODE_NAMES.size() ? NODE_NAMES[i] : to_string(i));
                string nj = (j < (int)NODE_NAMES.size() ? NODE_NAMES[j] : to_string(j));
                fout << ni << "," << nj << "," << tree[i][j] << "\n";
            }
    
            fout.close();
}

void export_set(const set<int>& S, int iteration) {
    string filename = "gh_tree_iteration_" + to_string(iteration) + "_set.csv";
    ofstream fout(filename);
    for (int v : S) {
        string name = (v < (int)NODE_NAMES.size() ? NODE_NAMES[v] : to_string(v));
        fout << name << "\n";
    }
    fout.close();

    // Human-readable set
    string member_file = "gh_tree_iteration_" + to_string(iteration) + "_set_members.txt";
    ofstream mf(member_file);
    mf << "{";
    bool first = true;
    for (int v : S) {
        if (!first) mf << ",";
        first = false;
        string name = (v < (int)NODE_NAMES.size() ? NODE_NAMES[v] : to_string(v));
        mf << name;
    }
    mf << "}" << "\n";
    mf.close();
}

void export_sets(const set<int>& S, const set<int>& all_nodes, int iteration) {
    ofstream fout("gh_sets_iteration_" + to_string(iteration) + ".csv");
    for (int i : all_nodes) {
        string name = (i < (int)NODE_NAMES.size() ? NODE_NAMES[i] : to_string(i));
        fout << name << "," << (S.count(i) ? "S" : "T") << "\n";
    }
    fout.close();

    ofstream hf("gh_sets_iteration_" + to_string(iteration) + "_human.txt");
    vector<string> s_members, t_members;
    for (int i : all_nodes) {
        string name = (i < (int)NODE_NAMES.size() ? NODE_NAMES[i] : to_string(i));
        if (S.count(i)) s_members.push_back(name);
        else t_members.push_back(name);
    }
    hf << "S-side: {";
    for (size_t k = 0; k < s_members.size(); ++k) {
        if (k) hf << ",";
        hf << s_members[k];
    }
    hf << "}\n";
    hf << "T-side: {";
    for (size_t k = 0; k < t_members.size(); ++k) {
        if (k) hf << ",";
        hf << t_members[k];
    }
    hf << "}\n";
    hf.close();
}


bool bfs(const vector<vector<int>>& cap, int s, int t, vector<int>& parent) {
    int n = cap.size();
    vector<bool> visited(n, false);
    queue<int> q;
    q.push(s);
    visited[s] = true;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v = 0; v < n; ++v) {
            if (!visited[v] && cap[u][v] > 0) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
                if (v == t) return true;
            }
        }
    }
    return false;
}

pair<int, set<int>> edmonds_karp(vector<vector<int>> capacity, int s, int t) {
    int n = capacity.size();
    vector<int> parent(n, -1);
    int max_flow = 0;

    while (bfs(capacity, s, t, parent)) {
        // Find bottleneck
        int path_flow = INT_MAX;
        int v = t;
        while (v != s) {
            int u = parent[v];
            path_flow = min(path_flow, capacity[u][v]);
            v = u;
        }

        v = t;
        while (v != s) {
            int u = parent[v];
            capacity[u][v] -= path_flow;
            capacity[v][u] += path_flow;
            v = u;
        }

        max_flow += path_flow;
    }

    set<int> reachable;
    vector<bool> visited(n, false);
    stack<int> st;
    st.push(s);
    visited[s] = true;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        reachable.insert(u);
        for (int v = 0; v < n; ++v) {
            if (!visited[v] && capacity[u][v] > 0) {
                visited[v] = true;
                st.push(v);
            }
        }
    }

    return {max_flow, reachable};
}
vector<vector<int>> gomory_hu_tree(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> parent(n, 0);
    vector<vector<int>> tree(n, vector<int>(n, 0));

    for (int s = 1; s < n; ++s) {
        int t = parent[s];

        auto [cut_value, S] = edmonds_karp(adj, s, t);

        tree[s][t] = tree[t][s] = cut_value;

        set<int> all_nodes;
        for (int i = 0; i < n; ++i) all_nodes.insert(i);

        export_tree_edges(tree, "gh_tree_iteration_" + to_string(s) + ".csv");
        export_tree_edges_named(tree, "gh_tree_iteration_" + to_string(s) + "_named.csv");
        export_set(S, s);
        export_sets(S, all_nodes, s);


        for (int i = 0; i < n; ++i) {
            if (i != s && parent[i] == t && S.count(i))
                parent[i] = s;
        }
        if (S.count(parent[s]))
            parent[s] = t;
    }

    return tree;
}

int main() {
    vector<vector<int>> adj = {
        {0, 10, 0, 0, 0, 8},   // a
        {10, 0, 4, 0, 2, 3},   // b
        {0, 4, 0, 5, 2, 4},    // c
        {0, 0, 5, 0, 7, 2},    // d
        {0, 2, 2, 7, 0, 3},    // e
        {8, 3, 4, 2, 3, 0}     // f
    };

    export_adj_matrix_named(adj, "gh_tree_iteration_0_named.csv");
   
    vector<vector<int>> tree = gomory_hu_tree(adj);

    export_tree_edges(tree, "gh_tree_final.csv");
    export_tree_edges_named(tree, "gh_tree_final_named.csv");

    return 0;
}
