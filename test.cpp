#include <bits/stdc++.h>

/*
    int INF = 1e9;
    V E K 받기

    vec[20001]; ( [u] = {v,w }); (페어)

    dist fill로 inf로 다 채우기

    cin >> u v w 받아서 벡터에 그대로 넣기

    가중치 비교해서 적은값 갱신하기

    빌때까지 푸시 팝 반복


    우선순위 q (오름차순) (페어) [ 거리, 정점 ]
    k 지점 0 넣기

*/
using namespace std;
const int INF = 1e9;
int V, E, K;

vector<pair<int, int>> vec[20001];
int dist[20001];

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    fill(dist, dist + 20001, INF);

    cin >> V >> E >> K;

    for (int i = 1; i <= E; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        vec[u].push_back({v, w});
    }
    dist[K] = 0;

    pq.push({0, K});

    while (!pq.empty())
    {
        int distance = pq.top().first;
        int top = pq.top().second;
        pq.pop();
        if (distance > dist[top])
            continue;
        for (int i = 0; i < vec[top].size(); i++)
        {
            if (dist[top] + vec[top][i].second < dist[vec[top][i].first])
            {
                dist[vec[top][i].first] = dist[top] + vec[top][i].second;
                pq.push({dist[vec[top][i].first], vec[top][i].first});
            }
        }
    }
    for (int i = 1; i <= V; i++)
    {
        if (dist[i] == INF)
            cout << "INF" << "\n";
        else
            cout << dist[i] << "\n";
    }
    return 0;
}