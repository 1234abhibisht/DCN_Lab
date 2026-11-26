import heapq
import math


def Dijkstra(adj, v) :
    pq = []  # priority queue
    distance = [math.inf] * v  # creates a list of size self.v having all elements to infinity(using math.inf)
    heapq.heappush(pq, (0, 0))
    distance[0] = 0
    while(len(pq) > 0) :
        node = pq[0][1]
        dist = pq[0][0]
        heapq.heappop(pq)
        if(dist > distance[node]) :
            continue
        for it in adj[node] :
            adjNode = it[0]
            edgeWt = it[1]
            if dist + edgeWt < distance[adjNode] :
                distance[adjNode] = dist + edgeWt
                heapq.heappush(pq, (distance[adjNode] ,adjNode))
    return distance

nodes = int(input("Enter number of nodes : "))
edges = int(input("Enter number of edges : "))
# adj = [0] * nodes  # creates a list of size nodes having all values 0's -> [0,0,0,0,0]
adj = [[] for i in range(nodes)]  # this will create a nested list 
for i in range(edges) :
    u, v, w = map(int, input().split())  # to take input in u,v,w in a single  call
                                         # without using u = int(input("Enter u : ")), for all thre
    adj[u].append((v, w))
    adj[v].append((u, w))
ans = Dijkstra(adj, v)
print(ans)

# Time Complexity = O(E logV)
# Space Complexity = O(E + V)