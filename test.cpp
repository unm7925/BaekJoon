#include <bits/stdc++.h>

/* 문제 수도 코드
    int N [도시] , M [버스], A[출발지점], B[끝지점] 선언;
    int cost[1001] => [도착지점] 까지 가는 비용
    int prev[1001] => 지나간 기록
    int INF = 1e9;
    vector[출발] = { 도착, 코스트 }
    pq = {비용, 도시} → pair는 첫 번째 값으로 정렬되라서, 비용을 앞에 둬야 싼 것부터 나옴 오름차순 정렬

    n m 받기
    for( m ) 까지 vec[출발] 도착 코스트 넣기

    a b 받기

    cost 모두 최댓값으로 채우기
    cost 출발 지점 값 0 대입
    첫 지점 pq 푸시하기 ( 첫지점이자 도착지점이 첫이니까 0, 코스트도 0);

    pq가 빌때까지 돌리기
    pq 탑 변수 빼기
    도착 지점일시 바로 값 출력

    코스트가 같은 출발지점 코스트 들 비교 시 더 높을경우 바로 패싱
    조건 밖 값 패싱

    조건 부합 시 다시 푸시 및 cost[다음지점] 값 갱신
*/
using namespace std;

int n, m, a, b;
int INF = 1e9;
vector<pair<int, int>> vec[1001];
int cost[1001];
int prevs[1001];

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> m;

    for (int i = 0; i < m; i++)
    {
        int start, end, money;

        cin >> start >> end >> money;

        vec[start].push_back({end, money});
    }

    cin >> a >> b;

    fill(cost, cost + 1001, INF);
    cost[a] = 0;
    pq.push({0, a});

    while (!pq.empty())
    {
        int money = pq.top().first;
        int node = pq.top().second;

        pq.pop();
        if (money > cost[node])
            continue;
        if (node == b)
        {
            cout << money << "\n";
            vector<int> v;
            int end = b;
            while (end != a)
            {
                v.push_back(end);
                end = prevs[end];
            }
            v.push_back(a);

            cout << v.size() << "\n";
            reverse(v.begin(), v.end());

            for (int i = 0; i < v.size(); i++)
            {
                cout << v[i] << " ";
            }
            return 0;
        }
        for (int i = 0; i < vec[node].size(); i++)
        {
            int vecF = vec[node][i].first;
            int vecS = vec[node][i].second;

            if (cost[node] + vecS < cost[vecF])
            {
                cost[vecF] = cost[node] + vecS;
                pq.push({cost[vecF], vecF});
                prevs[vecF] = node;
            }
        }
    }

    return 0;
}