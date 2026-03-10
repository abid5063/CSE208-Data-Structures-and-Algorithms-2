#include<bits/stdc++.h>
#define INF 99999999
using namespace std;

class Point
{
    public:
    double x, y;

    Point(double x, double y){
    this->x=x;
    this->y=y;
    }
};

class Graph
{
public:
    int V;
    vector<vector<int>> graph;

    Graph(int vertices) : V(vertices)
    {
        graph.resize(V, vector<int>(V, INF));
    }

    void set_edge_weight(int u, int v, int w)
    {
        graph[u][v] = w;
        graph[v][u] = w;
    }

    int get_weight(int u, int v)
    {
        return graph[u][v];
    }
};

Graph createRandomGraph(int numVertices)
{
    Graph graph(numVertices);
    vector<Point> points;

        srand(time(0));

    for (int i = 0; i < numVertices; ++i)
    {
        double x = (rand()%1000)/1000.0;
        double y = (rand()%1000)/1000.0;
        points.emplace_back(x, y);
    }

    for (int u = 0; u < numVertices; ++u)
    {
        for (int v = 0; v < numVertices; ++v)
        {
            double dx = points[u].x - points[v].x;
            double dy = points[u].y - points[v].y;
            double distance = sqrt(dx * dx + dy * dy);
            int weight = (int)(distance * 150 + 50);
            if(u==v)
            {
                graph.set_edge_weight(u, v, 0);
                graph.set_edge_weight(v, u, 0);
            }
            else
            {
                graph.set_edge_weight(u, v, weight);
                graph.set_edge_weight(v, u, weight);
            }
        }
    }

    return graph;
}



int Exact_tsp(vector<vector<int>> &graph, vector<int> &path)
{
    int n = graph.size();
    vector<vector<int>> dp(pow(2,n), vector<int>(n, INF));
    vector<vector<int>> prev(pow(2,n), vector<int>(n, -1));

    dp[1][0] = 0;

    for (int mask = 1; mask < (pow(2,n)); mask += 2)
    {
        for (int u = 1; u < n; ++u)
        {
            if (mask & (1 << u))
            {
                for (int v = 0; v < n; ++v)
                {
                    if (mask & (1 << v) && u != v)
                    {
                        if (dp[mask ^ (1 << u)][v] + graph[v][u] < dp[mask][u])
                        {
                            dp[mask][u] = dp[mask ^ (1 << u)][v] + graph[v][u];
                            prev[mask][u] = v;
                        }
                    }
                }
            }
        }
    }

    int optimalTour = INF;
    int lastNode = -1;
    for (int u = 1; u < n; ++u)
    {
        if (dp[(1 << n) - 1][u] + graph[u][0] < optimalTour)
        {
            optimalTour = dp[(1 << n) - 1][u] + graph[u][0];
            lastNode = u;
        }
    }

    path.clear();
    int mask = (1 << n) - 1;
    path.push_back(0);
    while (lastNode != -1)
    {
        path.push_back(lastNode);
        int prevNode = prev[mask][lastNode];
        mask ^= (1 << lastNode);
        lastNode = prevNode;
    }

    return optimalTour;
}


int calculate_tour_length(vector<int> tour,vector<vector<int>> graph ){
    int res=0;
    for (int i =0; i<tour.size()-1;i++){
        res+=graph[tour[i]][tour[i+1]];
    }
    return res;
}

int find_set(int u, vector<int> &parent) {
    if (parent[u] == -1)
        return u;
    return parent[u] = find_set(parent[u], parent);
}

vector<pair<int, int>> kruskal_mst(const Graph& graph)
{
    int V = graph.V;
    vector<pair<int, int>> mst;
    vector<pair<int, pair<int, int>>> edges;

    for (int u = 0; u < V; ++u)
    {
        for (int v = u + 1; v < V; ++v)
        {
            if (graph.graph[u][v] != INF)
            {
                edges.push_back({graph.graph[u][v], {u, v}});
            }
        }
    }

    sort(edges.begin(), edges.end());

    vector<int> parent(V, -1);

    for (const auto &edge : edges)
    {
        int weight = edge.first;
        int u = edge.second.first;
        int v = edge.second.second;

        int set_u = find_set(u, parent);
        int set_v = find_set(v, parent);

        if (set_u != set_v)
        {
            mst.push_back({u, v});
            parent[set_u] = set_v;
        }
    }

    return mst;
}
void set_edge_weight(unordered_map<int, vector<int>>& adj, int u, int v)
{
    adj[u].push_back(v);
    adj[v].push_back(u);
}

vector<int> dfs(const vector<pair<int, int>>& graph, int start)
{
    unordered_map<int, vector<int>> adj;

    for (const auto& edge : graph)
    {
        set_edge_weight(adj, edge.first, edge.second);
    }

    vector<int> path;
    vector<bool> visited(adj.size(), false);
    stack<int> stk;

    stk.push(start);

    while (!stk.empty())
    {
        int current = stk.top();
        stk.pop();

        if (!visited[current])
        {
            path.push_back(current);
            visited[current] = true;

            for (int neighbor : adj[current])
            {
                if (!visited[neighbor])
                {
                    stk.push(neighbor);
                }
            }
        }
    }

    return path;
}






int main()
{
    int x;
    cout<<"Enter the number of testcases:";
    cin>>x;
    for(int a=0;a<x;a++){
    int V = 20;
    Graph G = createRandomGraph(V);


    vector<int> exact_path;
    Exact_tsp(G.graph,exact_path);
    for (int vertex : exact_path)
    {
        cout << vertex << " ";
    }
    int cost1=calculate_tour_length(exact_path, G.graph);
    cout << "->Minimum TSP Tour Length: " << cost1 << endl;


    vector<int> dfs_path = dfs(kruskal_mst(G), 0);


    dfs_path.push_back(0);
    for (int vertex : dfs_path)
    {
        cout << vertex << " ";
    }
    int cost2=calculate_tour_length(dfs_path, G.graph);
    cout<<"->Minimum TSP Tour Length(approximate): " <<cost2<<endl;
    cout<<"(Test case,ratio)"<<'='<<'('<<a+1<<','<<((cost2*1.0)/cost1)<<')'<<endl<<endl;
    }

    return 0;
}
