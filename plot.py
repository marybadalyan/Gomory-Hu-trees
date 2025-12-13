import networkx as nx
import matplotlib.pyplot as plt

# --- Example Gomory–Hu tree edges (replace with C++ output if needed) ---
# Format: (u, v, weight)
GH_TREE_EDGES = [
    (0, 1, 8),
    (0, 5, 8),
    (1, 2, 4),
    (1, 4, 2),
    (2, 3, 5),
    (3, 4, 7),
    (2, 5, 4),
    (4, 5, 3)
]

# --- Create a graph ---
G = nx.Graph()
for u, v, w in GH_TREE_EDGES:
    G.add_edge(u, v, weight=w)

# --- Layout ---
pos = nx.spring_layout(G, seed=42)  # force-directed layout

# --- Draw nodes ---
nx.draw_networkx_nodes(G, pos, node_size=600, node_color="#4CAF50")

# --- Draw edges with weights ---
edges = G.edges(data=True)
edge_colors = [d['weight'] for (u, v, d) in edges]  # color by weight
weights = [d['weight'] for (u, v, d) in edges]

nx.draw_networkx_edges(G, pos, width=2, edge_color=edge_colors, edge_cmap=plt.cm.viridis)
nx.draw_networkx_labels(G, pos, font_size=12, font_color='white')

# --- Draw edge labels (weights) ---
edge_labels = {(u, v): d['weight'] for (u, v, d) in edges}
nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_labels)

plt.title("Gomory–Hu Tree", fontsize=16)
plt.axis('off')
plt.show()
