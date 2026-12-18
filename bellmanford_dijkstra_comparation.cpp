#include<iostream>
#include<vector>
#include<limits>
#include<chrono>
#include<fstream>
#include<string>
#include<random>

using namespace std;
constexpr int INF = numeric_limits<int>::max()/2;
using Clock = chrono::high_resolution_clock;

Clock::duration dijkstra(const vector<vector<pair<int, int>>> &graph, const int &n, const int &s){
    // Двумерный массив graph представляет из себя список смежности,
    // где массив с индексом i содержит смежные вершине с индексом i
    // вершины, являющиеся парами, где первое значение — индекс смежной вершины,
    // второе — вес соответствующего ребра.
    
    Clock::duration time;
    Clock::time_point t1, t2;

    vector<int> d(n, INF);
    d[s] = 0;
    vector<int> p(n, -1);   // -1 означает, что у вершины нет предка.
    vector<char> q(n, '0'); // Здесь замена списка вершин на массив флагов, 
                            // где q[i] == '0' информирует,
                            // что вершина с индексом i не посещена,
                            // а q[i] == '1', что посещена. 
    int i{}, v{}, u{}, w_vu{};
    size_t j{}, adj_count{};  // переменная adj_count — количество смежных вершин
    t1 = Clock::now();
    for(; i<n; ++i){
        v = -1;
        for(u=0; u<n; ++u){
            if(q[u]=='0' && (v==-1 || d[u]<d[v]))
                v = u;
        }
        q[v] = '1';
        adj_count = graph[v].size();
        for(j=0ull; j<adj_count; ++j){
            u = graph[v][j].first;
            w_vu = graph[v][j].second;
            if(q[u]=='0' && d[u] > d[v]+w_vu){
                d[u] = d[v]+w_vu;
                p[u] = v;
            }
        }
    }
    t2 = Clock::now();
    time = t2-t1;
    return time;
}

struct Edge{
    int u{}, v{}, w_uv{};
    Edge() = default;
    Edge(int u1, int v1, int w_uv1): u(u1), v(v1), w_uv(w_uv1) {};
};

Clock::duration bellman_ford(const vector<Edge> &edges, const int &n, const int &s){
    // Массив edges — ребра, где
    // переменная u — индекс исходящей вершины,
    // переменная v — индекс входящей вершины,
    // переменная w_uv — вес ребра.
    
    Clock::duration time;
    Clock::time_point t1, t2;

    vector<int> d(n, INF);
    d[s] = 0;
    vector<int> p(n, -1);   // -1 означает, что у вершины нет предка.
    int i{}, u{}, v{}, w_uv{};
    size_t j{}, m = edges.size();  // переменная adj_count — количество смежных вершин
    t1 = Clock::now();
    for(; i<n-1; ++i){
        for(j=0ull; j<m; ++j){
            u = edges[j].u;
            v = edges[j].v;
            w_uv = edges[j].w_uv;
            if(d[v] > d[u]+w_uv){
                d[v] = d[u]+w_uv;
                p[v] = u;
            }
        }
    }
    for(j=0ull; j<m; ++j){
        u = edges[j].u;
        v = edges[j].v;
        w_uv = edges[j].w_uv;
        if(d[v] > d[u]+w_uv){   // т.к. на вход не будет подаваться граф с 
            return time;        // отрицательными весами ребер 
                                // (для корректной работы алгоритма Дейкстры), 
                                // эта проверка не даст True
        }
    }
    t2 = Clock::now();
    time = t2-t1;
    return time;
}

int main(void){
    const int TEST_RUNS = 100;

    mt19937 gen(67);
    uniform_int_distribution<int> weight_distrib(1, 1000);

    vector<int> n_sizes {
        100, 200, 500, 1000, 2000, 5000, 10000
    };
    vector<int> m_sizes {
        100, 200, 500, 1000, 2000, 5000, 10000
    };

    // m = 1000, n — разный.
    ofstream file1("comparation_by_n.csv");
    file1 << "n;m;Dijkstra’s algorithm;Bellman-Ford algorithm\n";
    int m = 1000;
    for(int n: n_sizes){
        uniform_int_distribution<int> vertices_distrib(0, n-1);
        int u{}, v{}, w_uv{}, s{},count{};
        vector<vector<pair<int, int>>> graph (n);
        vector<Edge> edges (m);
        Clock::duration time_sum_dijkstra {};
        Clock::duration time_sum_bellman_ford {};
        for(int i=0; i<TEST_RUNS; ++i){
            // Генерация графа и ребер из случайных вершин u и v в интервале от 0 до n-1
            // и из случайного веса w_uv в интервале от 1 до 1000.
            for(count=0; count < m; ++count){
                u = vertices_distrib(gen);
                v = vertices_distrib(gen);
                w_uv = weight_distrib(gen);
                graph[u].push_back(pair<int,int> {v, w_uv});
                edges[count] = Edge(u, v, w_uv);
            }
            s = vertices_distrib(gen); // Случайная исходная вершина s в интервале от 0 до n-1.
            time_sum_dijkstra += dijkstra(graph, n, s);
            time_sum_bellman_ford += bellman_ford(edges, n, s);
            for(int j=0; j<n; ++j) graph[j].clear();
        }
        file1 << n << ';' << m << ';';
        file1 << chrono::duration_cast<chrono::microseconds>(time_sum_dijkstra).count()/static_cast<double>(TEST_RUNS);
        file1 << ';';
        file1 << chrono::duration_cast<chrono::microseconds>(time_sum_bellman_ford).count()/static_cast<double>(TEST_RUNS);
        file1 << '\n'; 
    }
    file1.close();

    // n = 1000, m — разный.
    ofstream file2("comparation_by_m.csv");
    file2 << "n;m;Dijkstra’s algorithm;Bellman-Ford algorithm\n";
    int n = 1000;
    uniform_int_distribution<int> vertices_distrib(0, n-1);
    for(int m: m_sizes){
        int u{}, v{}, w_uv{}, s{},count{};
        vector<vector<pair<int, int>>> graph (n);
        vector<Edge> edges (m);
        Clock::duration time_sum_dijkstra {};
        Clock::duration time_sum_bellman_ford {};
        for(int i=0; i<TEST_RUNS; ++i){
            // Генерация графа и ребер из случайных вершин u и v в интервале от 0 до n-1
            // и из случайного веса w_uv в интервале от 1 до 1000.
            for(count=0; count < m; ++count){
                u = vertices_distrib(gen);
                v = vertices_distrib(gen);
                w_uv = weight_distrib(gen);
                graph[u].push_back(pair<int,int> {v, w_uv});
                edges[count] = Edge(u, v, w_uv);
            }
            s = vertices_distrib(gen); // Случайная исходная вершина s в интервале от 0 до n-1.
            time_sum_dijkstra += dijkstra(graph, n, s);
            time_sum_bellman_ford += bellman_ford(edges, n, s);
            for(int j=0; j<n; ++j) graph[j].clear();
        }
        file2 << n << ';' << m << ';';
        file2 << chrono::duration_cast<chrono::microseconds>(time_sum_dijkstra).count()/static_cast<double>(TEST_RUNS);
        file2 << ';';
        file2 << chrono::duration_cast<chrono::microseconds>(time_sum_bellman_ford).count()/static_cast<double>(TEST_RUNS);
        file2 << '\n'; 
    }
    file2.close();
    return 0;
}