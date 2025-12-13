import networkx as nx
import matplotlib.pyplot as plt
import csv
import glob
import math

# Get all the generated CSV files for each iteration, sorted
files = sorted(glob.glob("gh_tree_iteration_*_named.csv"))

if not files:
    print("Error: No Gomory-Hu tree iteration files found (e.g., gh_tree_iteration_1_named.csv).")
    print("Make sure the C++ code has been compiled and run successfully.")
    exit()

num_plots = len(files)
print(f"Found {num_plots} Gomory-Hu Tree iteration files to plot.")

# --- 1. Determine optimal grid layout (rows x columns) ---
# We try to make the grid as square as possible
rows = math.floor(math.sqrt(num_plots))
cols = math.ceil(num_plots / rows)

# --- 2. Create the figure and subplots ---
# figsize is adjusted based on the number of plots for better readability
fig, axes = plt.subplots(rows, cols, figsize=(5 * cols, 5 * rows))
fig.suptitle("Gomory–Hu Tree Construction Iterations", fontsize=20, y=1.02)

# Flatten the axes array for easy indexing, especially for 1-row/1-column cases
axes = axes.flatten() if num_plots > 1 else [axes]

# --- 3. Iterate through files and plot on the subplots ---
for i, f in enumerate(files):
    # Select the current subplot axis
    ax = axes[i]
    
    G = nx.Graph()
    with open(f, newline='') as csvfile:
        reader = csv.reader(csvfile)
        for row in reader:
            u, v, weight = row[0], row[1], int(row[2])
            G.add_edge(u, v, weight=weight)

    # Plotting setup remains the same, but we pass the 'ax' argument
    pos = nx.spring_layout(G, seed=42)
    
    # Nodes
    nx.draw_networkx_nodes(G, pos, node_size=300, node_color="#4CAF50", ax=ax)
    
    # Edges and weights
    edges = G.edges(data=True)
    edge_colors = [d['weight'] for (u, v, d) in edges]
    nx.draw_networkx_edges(G, pos, width=1.5, edge_color=edge_colors, edge_cmap=plt.cm.viridis, ax=ax)
    
    # Labels
    nx.draw_networkx_labels(G, pos, font_size=8, font_color='white', ax=ax)
    edge_labels = {(u, v): d['weight'] for (u, v, d) in edges}
    nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_labels, font_size=7, ax=ax)
    
    # Title and cleanup
    iteration_num = f.split('_')[2] 
    ax.set_title(f"Iteration {iteration_num}", fontsize=12)
    ax.axis('off')

# --- 4. Hide any unused subplots (if num_plots < rows * cols) ---
for i in range(num_plots, rows * cols):
    fig.delaxes(axes[i])

# Adjust layout to prevent titles/labels from overlapping
plt.tight_layout(rect=[0, 0.03, 1, 0.98]) 

# --- 5. Display the single figure containing all plots at the end ---
plt.show()

# Optional: Save the combined figure as a single SVG
plt.savefig("gh_tree_all_iterations_combined.svg", format='svg')
print("\nSaved combined plot as: gh_tree_all_iterations_combined.svg")