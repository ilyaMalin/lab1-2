import networkx as nx
import matplotlib.pyplot as plt
from collections import deque, defaultdict
import os

if not os.path.exists('output'):
    os.makedirs('output')

def visualize_hk(edges_list, left_side):
    adj = defaultdict(list)
    G = nx.Graph()
    for u, v in edges_list:
        adj[u].append(v)
        adj[v].append(u)
        G.add_edge(u, v)

    right_side = [node for node in G.nodes() if node not in left_side]

    pos = {}
    pos.update((node, (1, i)) for i, node in enumerate(left_side))
    pos.update((node, (2, i)) for i, node in enumerate(right_side))

    match_l = {u: None for u in left_side}
    match_r = {}
    dist = {}
    step = 0

    def draw_state(title, current_node=None, matched_edge=None):
        nonlocal step
        step += 1
        plt.clf()

        plt.savefig(f'output/hk_step_{step:03d}.png', bbox_inches='tight')

        matching_edges = [(u, v) for u, v in match_l.items() if v is not None]
        other_edges = [e for e in G.edges() if e not in matching_edges and (e[1], e[0]) not in matching_edges]

        nx.draw_networkx_nodes(G, pos, nodelist=left_side, node_color='skyblue', node_size=800)
        nx.draw_networkx_nodes(G, pos, nodelist=right_side, node_color='orange', node_size=800)

        if current_node:
            nx.draw_networkx_nodes(G, pos, nodelist=[current_node], node_color='yellow', node_size=1000,
                                   edgecolors='black')

        nx.draw_networkx_edges(G, pos, edgelist=other_edges, edge_color='lightgray', width=1, style='dashed')
        nx.draw_networkx_edges(G, pos, edgelist=matching_edges, edge_color='green', width=3)

        nx.draw_networkx_labels(G, pos)

        plt.title(f"Шаг {step}: {title}\nПаросочетаний: {len(matching_edges)}", fontsize=10)
        plt.savefig(f'output/hk_step_{step:03d}.png', bbox_inches='tight')
        plt.pause(0.5)

    def bfs():
        queue = deque()
        for u in left_side:
            if match_l[u] is None:
                dist[u] = 0
                queue.append(u)
            else:
                dist[u] = float('inf')
        dist[None] = float('inf')

        while queue:
            u = queue.popleft()
            if u is not None and dist[u] < dist[None]:
                for v in adj.get(u, []):
                    next_u = match_r.get(v)
                    if next_u not in dist or dist[next_u] == float('inf'):
                        if next_u is None:
                            dist[None] = dist[u] + 1
                        else:
                            dist[next_u] = dist[u] + 1
                            queue.append(next_u)
        return dist[None] != float('inf')

    def dfs(u):
        if u is not None:
            draw_state(f"DFS проверяет вершину {u}", current_node=u)
            for v in adj.get(u, []):
                next_u = match_r.get(v)
                target_dist = dist[None] if next_u is None else dist[next_u]
                if target_dist == dist[u] + 1:
                    if dfs(next_u):
                        match_r[v] = u
                        match_l[u] = v
                        draw_state(f"Найдено/обновлено ребро ({u}, {v})")
                        return True
            dist[u] = float('inf')
            return False
        return True

    plt.ion()
    fig = plt.figure(figsize=(10, 7))
    draw_state("Начало работы алгоритма")

    while bfs():
        draw_state("BFS нашел кратчайшие пути, запускаем DFS")
        for u in left_side:
            if match_l[u] is None:
                dfs(u)

    draw_state("Алгоритм завершен")
    plt.ioff()
    plt.show()

left_nodes = ['A', 'B', 'C']
complex_edges = [
    ('A', 'G'), ('B', 'G'), ('B', 'H'), ('C', 'H')
]

visualize_hk(complex_edges, left_nodes)