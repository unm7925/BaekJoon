#include <bits/stdc++.h>

/*
    [입력]
    V E / K / 간선 E줄 (u v w) : u → v 방향, 가중치 w
    정점 번호는 1부터 V까지 → 배열 크기 V + 1

    [저장]
    인접 행렬은 20000 x 20000 x 4바이트 = 1.6GB라 불가
    → 인접 리스트 vector<pair<int,int>> adj[20001]
       adj[u]에 {v, w} 저장 (방향 그래프라 한쪽만)

    [꺼내는 순서]
    가중치가 1~10으로 다양해서 덱(0-1 BFS)은 못 씀
    → 우선순위 큐로 "거리가 가장 짧은 것"부터 꺼냄
       기본은 큰 값부터라 greater로 작은 값부터
       pair는 앞부터 비교하니까 {거리, 정점} 순서

    [갱신 방식]
    간선마다 비용이 달라서 먼저 발견한 거리가 최단이 아닐 수 있음
    → 넣을 때 방문 처리 X
    → dist[u] + w < dist[v]일 때만 갱신하고 pq에 넣음
    꺼낸 거리 d가 dist[u]보다 크면 옛날 기록이라 건너뜀

    [출력]
    dist[i]가 INF 그대로면 "INF", 아니면 dist[i]
*/

using namespace std;

int v, e, k;

vector<pair<int, int>> vec[20001];
int dist[20001];

const int INF = 1e9;

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> v >> e >> k;

    for (int i = 0; i < e; i++)
    {
        int u, v2, w;
        cin >> u >> v2 >> w;
        vec[u].push_back({v2, w});
    }

    fill(dist, dist + 20001, INF);

    dist[k] = 0;
    pq.push({0, k});

    while (!pq.empty())
    {
        int distance = pq.top().first;
        int node = pq.top().second;

        pq.pop();
        if (distance > dist[node])
            continue;

        for (int i = 0; i < vec[node].size(); i++)
        {
            int first = vec[node][i].first;
            int second = vec[node][i].second;
            if (dist[node] + second < dist[first])
            {
                dist[first] = dist[node] + second;
                pq.push({dist[first], first});
            }
        }
    }

    for (int i = 1; i <= v; i++)
    {
        if (dist[i] == INF)
            cout << "INF" << "\n";
        else
            cout << dist[i] << "\n";
    }

    return 0;
}