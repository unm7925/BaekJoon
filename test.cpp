#include <bits/stdc++.h>

/* 문제 수도 코드
    int N M X INF 선언
    INF = 1e9;

    vector<pair<int,int>> start랑 end 두개 만듦 ( 왕복 이기에 )
    pq ( 순환 게산용 )
    int times[2001]; 시간 저장용

*/
using namespace std;

int N, M, X;
int INF = 1e9;

vector<pair<int, int>> start[1001];

vector<pair<int, int>> endPoint[1001];

vector<int> dijkstra(vector<pair<int, int>> graph[], int from)
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    vector<int> dist(N + 1, INF);

    dist[from] = 0;

    pq.push({0, from});

    while (!pq.empty())
    {
        int cost = pq.top().first;
        int node = pq.top().second;

        pq.pop();

        if (dist[node] < cost)
            continue;

        for (int i = 0; i < graph[node].size(); i++)
        {
            int startNode = graph[node][i].first;
            int startCost = graph[node][i].second;

            if (dist[node] + startCost < dist[startNode])
            {
                dist[startNode] = dist[node] + startCost;
                pq.push({dist[startNode], startNode});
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

    cin >> N >> M >> X;

    for (int i = 0; i < M; i++)
    {
        int s, e, t;
        cin >> s >> e >> t;

        start[s].push_back({e, t});

        endPoint[e].push_back({s, t});
    }

    vector<int> back = dijkstra(start, X);
    vector<int> go = dijkstra(endPoint, X);
    int max = -1;
    for (int i = 1; i <= N; i++)
    {
        if (back[i] == INF || go[i] == INF)
            continue;
        if (back[i] + go[i] > max)
        {
            max = back[i] + go[i];
        }
    }

    cout << max;
    return 0;
}