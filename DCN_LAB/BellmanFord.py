import math

def bellmanFord(adj, nodes) :
    distance = [math.inf] * nodes
    distance[0] = 0
    for i in range(0, nodes - 1) :
        for it in adj :
            node = it[0]
            adjNode = it[1]
            edgeWt = it[2]
            if distance[node] != math.inf and distance[node] + edgeWt < distance[adjNode] :
                distance[adjNode] = distance[node] + edgeWt

    # check for negative cycle, if 
    for it in adj :
        node = it[0]
        adjNode = it[1]
        edgeWt = it[2]
        if distance[node] != math.inf and distance[node] + edgeWt < distance[adjNode] :
            return -1
        
    return distance

nodes = int(input("Enter number of nodes : "))
edges = int(input("Enter number of edges : "))
adj = [[] for i in range(nodes)]
for i in range(nodes) :
    u, v, w = map(int, input().split())
    adj.append((u, v, w))
ans = bellmanFord(adj, nodes)