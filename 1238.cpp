#include <bits/stdc++.h>

using namespace std;

/*
    int N M X;
    int INF = 1e9;
    int min = -1;

    vector<pair<int,int>> grid[1001];

    함수 안
        int dist[1001]
        pq<pair<int,int>, 벡ㅌㅓ페어, 오름차순

    각 노드 출발 지점 부터 -> X까지 , X부터 각 노드 출발 지점 까지

    */
int N, M, X;
int INF = 1e9;
long long answer = -1;

vector<pair<int, int>> grid[1001];

int distanceVec(int A, int B)
{
    int dist[1001];
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    fill(dist, dist + 1001, INF);
    dist[A] = 0;

    pq.push({0, A});

    while (!pq.empty())
    {
        int distance = pq.top().first;
        int node = pq.top().second;

        pq.pop();

        if (dist[node] < distance)
            continue;

        if (node == B)
            return dist[node];

        for (int i = 0; i < grid[node].size(); i++)
        {
            int end = grid[node][i].first;
            int road = grid[node][i].second;

            if (dist[node] + road < dist[end])
            {
                dist[end] = dist[node] + road;
                pq.push({dist[end], end});
            }
        }
    }
    return INF;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M >> X;

    for (int i = 0; i < M; i++)
    {
        int start, end, distance;
        cin >> start >> end >> distance;

        grid[start].push_back({end, distance});
    }

    for (int i = 1; i <= N; i++)
    {
        long long A = (long long)distanceVec(i, X) + distanceVec(X, i);
        if (A >= INF)
            continue;
        if (answer < A)
            answer = A;
    }

    cout << answer;

    return 0;
}