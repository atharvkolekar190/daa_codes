#include <bits/stdc++.h>
using namespace std;
struct Node
{
    vector<int> path; // partial path (sequence of cities visited)
    vector<bool> visited;
    int level; // number of cities visited so far
    int cost;  // actual cost so far
    int bound; // estimated lower bound of total cost
    bool operator>(const Node &other) const
    {
        return bound > other.bound; // min-heap based on bound
    }
};
int N;                    // number of cities
vector<vector<int>> dist; // distance matrix
int bestCost = INT_MAX;
vector<int> bestPath;
int calculateBound(const Node &node)
{
    int bound = node.cost;
    for (int i = 0; i < N; i++)
    {
        if (!node.visited[i])
        {
            int minEdge = INT_MAX;
            for (int j = 0; j < N; j++)
            {
                if (i != j && dist[i][j] > 0)     
                    minEdge = min(minEdge, dist[i][j]);
    }
            if (minEdge != INT_MAX)
                bound += minEdge;
        }
    }
    return bound;
}
void tspLCBB(int start)
{
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    Node root;
    root.path = {start};
    root.visited.assign(N, false);
    root.visited[start] = true;
    root.level = 1;
    root.cost = 0;
    root.bound = calculateBound(root);
    pq.push(root);
    while (!pq.empty())
    {
        Node curr = pq.top();
        pq.pop();
        if (curr.bound >= bestCost)
            continue;
        if (curr.level == N)
        {
            int finalCost = curr.cost + dist[curr.path.back()][start];
            if (finalCost < bestCost)
            {
                bestCost = finalCost;
                bestPath = curr.path;
            }
            continue;
        }
        for (int next = 0; next < N; next++)
        {
            if (!curr.visited[next])
            {
                Node child;
                child.path = curr.path;
                child.path.push_back(next);
                child.visited = curr.visited;
                child.visited[next] = true;
                child.level = curr.level + 1;
                child.cost = curr.cost + dist[curr.path.back()][next];
                child.bound = calculateBound(child);
                if (child.bound < bestCost) // explore promising paths
                    pq.push(child);
            }
        }
    }
}

int main()
{
    cout << "Enter number of cities: ";
    cin >> N;

    dist.assign(N, vector<int>(N));
    cout << "Enter distance matrix:\n";
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> dist[i][j];
    int start = 0;
    cout << "\nStarting from city: " << start << "\n";
    tspLCBB(start);
    cout << "\nOptimal Route: ";
    for (int city : bestPath)
        cout << city << " -> ";
    cout << bestPath[0] << "\n";
    cout << "Minimum Cost: " << bestCost << "\n";
    return 0;
}
