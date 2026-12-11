#include <bits/stdc++.h>

using namespace std;

const int INF = 1e9;
int n, e;
vector<pair<int, int>> vec[801];

vector<int> dijkstra(int start)
{
    vector<int> dist(n + 1, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[start] = 0;

    pq.push({0, start});

    while (!pq.empty())
    {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u])
            continue;

        for (int i = 0; i < vec[u].size(); i++)
        {
            int next = vec[u][i].first;
            int w = vec[u][i].second;

            if (dist[u] + w < dist[next])
            {
                dist[next] = dist[u] + w;
                pq.push({dist[next], next});
            }
        }
    }
    return dist;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> e;

    for (int i = 0; i < e; i++)
    {
        int a, b, c;
        cin >> a >> b >> c;

        vec[a].push_back({b, c});
        vec[b].push_back({a, c});
    }
    int v1, v2;
    cin >> v1 >> v2;

    vector<int> d1 = dijkstra(1);
    vector<int> dv1 = dijkstra(v1);
    vector<int> dv2 = dijkstra(v2);

    long long A = (long long)d1[v1] + dv1[v2] + dv2[n];
    long long B = (long long)d1[v2] + dv1[v2] + dv1[n];

    long long ans = min(A, B);

    if (ans >= INF)
        cout << -1;
    else
        cout << ans;

    return 0;
}