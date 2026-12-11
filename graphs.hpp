#pragma once

#include<unordered_map>
#include<vector>
#include<cstddef>
#include<queue>
#include<stack>
#include<unordered_set>
#include<limits>
#include<algorithm>
#include<functional>
#include<stdexcept>

namespace graphs {
    template<typename Vertex, typename Weight = std::size_t>
    struct Edge {
        Vertex u;
        Vertex v;
        Weight w;

        Edge(Vertex u, Vertex v, Weight w = Weight()) : u(u), v(v), w(w) {}

        bool operator<(const Edge& o) const { return w < o.w; }
        bool operator>(const Edge& o) const { return w > o.w; }
    };

    template<typename Vertex, typename Weight = std::size_t>
    class Graph {
        std::unordered_map<Vertex, std::vector<std::pair<Vertex, Weight>>> _adj;

        public:
            Graph() : _adj() {}
            ~Graph() = default;

            Graph(const Graph&) = delete;
            Graph& operator=(const Graph&) = delete;
            Graph(Graph&&) = default;
            Graph& operator=(Graph&&) = default;

            void add_vertex(const Vertex& v) { _adj.insert({v, {}}); }

            void add_directed_edge(const Vertex& u, const Vertex& v, Weight w = Weight()) {
                if(!_adj.contains(u)) { add_vertex(u); }
                if(!_adj.contains(v)) { add_vertex(v); }
                _adj[u].push_back({v, w});
            }

            void add_edge(const Vertex& u, const Vertex& v, Weight w = Weight()) {
                add_directed_edge(u, v, w);
                if(u != v) { add_directed_edge(v, u, w); }
            }

            void remove_directed_edge(const Vertex& u, const Vertex& v) {
                if(_adj.contains(u)) {
                    std::erase_if(_adj[u], [&](const auto& e) { return e.first == v; });
                }
            }

            void remove_edge(const Vertex& u, const Vertex& v) {
                remove_directed_edge(u, v);
                if(u != v) { remove_directed_edge(v, u); }
            }

            void remove_vertex(const Vertex& v) {
                _adj.erase(v);
                for(auto& [vertex, adj_edges] : _adj) {
                    std::erase_if(adj_edges, [&](const auto& e) { return e.first == v; });
                }
            }

            std::size_t out_degree(const Vertex& v) const {
                return _adj.contains(v) ? _adj.at(v).size() : 0;
            }

            std::size_t in_degree(const Vertex& v) const {
                std::size_t indeg = 0;
                for(const auto& [vertex, adj_edges] : _adj) {
                    if(vertex == v) { continue; }
                    for(const auto& [nbr, _] : adj_edges) {
                        if(nbr == v) { ++indeg; }
                    }
                }
                return indeg;
            }

            std::unordered_map<Vertex, std::vector<std::pair<Vertex, Weight>>>& operator()() { return _adj; }
            std::vector<std::pair<Vertex, Weight>>& operator[](const Vertex& v) { return _adj[v]; }
            const std::unordered_map<Vertex, std::vector<std::pair<Vertex, Weight>>>& operator()() const { return _adj; }
            const std::vector<std::pair<Vertex, Weight>>& operator[](const Vertex& v) const { return _adj.at(v); }

            std::vector<Edge<Vertex, Weight>> edges() const {
                std::vector<Edge<Vertex, Weight>> res;
                for(const auto& [u, adj_edges] : _adj) {
                    for(const auto& [v, w] : adj_edges) {
                        res.emplace_back(u, v, w);
                    }
                }
                return res;
            }
    };

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Vertex> bfs(const Graph<Vertex, Weight>& g, const Vertex& start) {
        std::vector<Vertex> res;
        if(!g().contains(start)) { return res; }

        std::queue<Vertex> q;
        std::unordered_set<Vertex> vis;

        q.push(start);
        vis.insert(start);

        while(!q.empty()) {
            Vertex temp = q.front();
            q.pop();

            for(const auto& [nbr, _] : g[temp]) {
                if(!vis.contains(nbr)) {
                    vis.insert(nbr);
                    q.push(nbr);
                }
            }

            res.push_back(temp);
        }

        return res;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Vertex> pre_dfs(const Graph<Vertex, Weight>& g, const Vertex& start) {
        std::vector<Vertex> res;
        if(!g().contains(start)) { return res; }

        std::stack<Vertex> st;
        std::unordered_set<Vertex> vis;

        st.push(start);

        while(!st.empty()) {
            Vertex temp = st.top();
            st.pop();

            if(vis.contains(temp)) { continue; }

            vis.insert(temp);
            res.push_back(temp);

            for(const auto& [nbr, _] : g[temp]) {
                if(!vis.contains(nbr)) { st.push(nbr); }
            }
        }

        return res;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Vertex> post_dfs(const Graph<Vertex, Weight>& g, const Vertex& start, std::vector<Vertex>& res) {
        if(!g().contains(start)) { return res; }

        std::unordered_set<Vertex> vis;

        std::function<void(const Vertex&)> dfs = [&](const Vertex& u) {
            vis.insert(u);
            for(const auto& [nbr, _] : g[u]) {
                if(!vis.contains(nbr)) { dfs(nbr); }
            }
            res.push_back(u);
        };

        dfs(start);
        return res;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Vertex> post_dfs(const Graph<Vertex, Weight>& g, const Vertex& start) {
        std::vector<Vertex> res;
        post_dfs(g, start, res);
        return res;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Vertex> topological_sort(const Graph<Vertex, Weight>& g) {
        std::unordered_map<Vertex, std::size_t> indegs;
        std::vector<Vertex> res;

        for(const auto& [v, _] : g()) { indegs[v] = 0; }
        for(const auto& [u, adj_edges] : g()) {
            for(const auto& [nbr, _] : adj_edges) {
                ++indegs[nbr];
            }
        }

        std::queue<Vertex> q;
        for(const auto& [v, deg] : indegs) {
            if(deg == 0) { q.push(v); }
        }

        while(!q.empty()) {
            Vertex temp = q.front();
            q.pop();

            res.push_back(temp);

            for(const auto& [nbr, _] : g[temp]) {
                if(--indegs[nbr] == 0) { q.push(nbr); }
            }
        }

        return res;
    }

    template<typename Vertex, typename Weight = std::size_t>
    bool is_dag(const Graph<Vertex, Weight>& g) {
        std::unordered_map<Vertex, int> state;

        std::function<bool(const Vertex&)> dfs_cycle = [&](const Vertex& u) -> bool {
            state[u] = 1;
            for(const auto& [v, _] : g[u]) {
                if(state[v] == 1) { return true; }
                if(state[v] == 0 && dfs_cycle(v)) { return true; }
            }
            state[u] = 2;
            return false;
        };

        for(const auto& [u, _] : g()) {
            if(state[u] == 0 && dfs_cycle(u)) { return false; }
        }
        return true;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::unordered_map<Vertex, Weight> dijkstra(const Graph<Vertex, Weight>& g, const Vertex& start) {
        const Weight INF = std::numeric_limits<Weight>::max();
        std::unordered_map<Vertex, Weight> dist;
        for(const auto& [v, _] : g()) { dist[v] = INF; }
        if(!dist.contains(start)) { return dist; }

        using PQItem = std::pair<Weight, Vertex>;
        std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;

        dist[start] = Weight{};
        pq.push({Weight{}, start});

        while(!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if(d > dist[u]) { continue; }

            for(const auto& [v, w] : g[u]) {
                if(dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }
        return dist;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::unordered_map<Vertex, Weight> edge_relaxation_shortest_path(const Graph<Vertex, Weight>& g, const Vertex& start) {
        const Weight INF = std::numeric_limits<Weight>::max();
        std::unordered_map<Vertex, Weight> dist;
        std::unordered_set<Vertex> vis;
        std::vector<Vertex> topo;

        for(const auto& [v, _] : g()) { dist[v] = INF; }
        if(!dist.contains(start)) { return dist; }

        std::function<void(const Vertex&)> dfs_topo = [&](const Vertex& u) {
            vis.insert(u);
            for(const auto& [v, _] : g[u]) {
                if(!vis.contains(v)) { dfs_topo(v); }
            }
            topo.push_back(u);
        };

        for(const auto& [u, _] : g()) {
            if(!vis.contains(u)) { dfs_topo(u); }
        }
        std::reverse(topo.begin(), topo.end());

        dist[start] = Weight{};
        for(const auto& u : topo) {
            if(dist[u] == INF) { continue; }
            for(const auto& [v, w] : g[u]) {
                if(dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                }
            }
        }
        return dist;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::unordered_map<Vertex, Weight> bellman_ford(const Graph<Vertex, Weight>& g, const Vertex& start) {
        const Weight INF = std::numeric_limits<Weight>::max();
        std::unordered_map<Vertex, Weight> dist;
        for(const auto& [v, _] : g()) { dist[v] = INF; }
        if(!dist.contains(start)) { return dist; }

        dist[start] = Weight{};
        std::size_t V = g().size();
        auto all_edges = g.edges();

        for(std::size_t i = 0; i + 1 < V; ++i) {
            bool updated = false;
            for(const auto& e : all_edges) {
                if(dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                    dist[e.v] = dist[e.u] + e.w;
                    updated = true;
                }
            }
            if(!updated) { break; }
        }

        for(const auto& e : all_edges) {
            if(dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                throw std::runtime_error("negative weight cycle detected");
            }
        }
        return dist;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Edge<Vertex, Weight>> kruskal(const Graph<Vertex, Weight>& g) {
        std::unordered_map<Vertex, Vertex> parent;
        std::unordered_map<Vertex, std::size_t> rank;
        for(const auto& [v, _] : g()) {
            parent[v] = v;
            rank[v] = 0;
        }

        std::function<Vertex(const Vertex&)> find = [&](const Vertex& x) -> Vertex {
            if(parent[x] != x) { parent[x] = find(parent[x]); }
            return parent[x];
        };

        auto unite = [&](const Vertex& a, const Vertex& b) -> bool {
            Vertex ra = find(a);
            Vertex rb = find(b);
            if(ra == rb) { return false; }
            if(rank[ra] < rank[rb]) { std::swap(ra, rb); }
            parent[rb] = ra;
            if(rank[ra] == rank[rb]) { ++rank[ra]; }
            return true;
        };

        auto all_edges = g.edges();
        std::sort(all_edges.begin(), all_edges.end());

        std::vector<Edge<Vertex, Weight>> mst;
        for(const auto& e : all_edges) {
            if(unite(e.u, e.v)) {
                mst.push_back(e);
            }
        }
        return mst;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Edge<Vertex, Weight>> prims(const Graph<Vertex, Weight>& g) {
        std::vector<Edge<Vertex, Weight>> mst;
        std::unordered_set<Vertex> vis;
        std::priority_queue<Edge<Vertex, Weight>, std::vector<Edge<Vertex, Weight>>, std::greater<Edge<Vertex, Weight>>> pq;

        for(const auto& [start, _] : g()) {
            if(vis.contains(start)) { continue; }
            vis.insert(start);
            for(const auto& [nbr, w] : g[start]) {
                if(!vis.contains(nbr)) { pq.emplace(start, nbr, w); }
            }

            while(!pq.empty()) {
                Edge<Vertex, Weight> e = pq.top();
                pq.pop();

                if(vis.contains(e.v)) { continue; }
                vis.insert(e.v);
                mst.push_back(e);

                for(const auto& [nbr, nw] : g[e.v]) {
                    if(!vis.contains(nbr)) { pq.emplace(e.v, nbr, nw); }
                }
            }
        }
        return mst;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<std::vector<Vertex>> connected_components(const Graph<Vertex, Weight>& g) {
        std::unordered_set<Vertex> vis;
        std::vector<std::vector<Vertex>> components;

        for(const auto& [start, _] : g()) {
            if(vis.contains(start)) { continue; }
            std::vector<Vertex> comp;
            std::queue<Vertex> q;
            q.push(start);
            vis.insert(start);

            while(!q.empty()) {
                Vertex u = q.front();
                q.pop();
                comp.push_back(u);

                for(const auto& [v, _w] : g[u]) {
                    if(!vis.contains(v)) {
                        vis.insert(v);
                        q.push(v);
                    }
                }
            }
            components.push_back(std::move(comp));
        }
        return components;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<std::vector<Vertex>> strong_components(const Graph<Vertex, Weight>& g) {
        std::unordered_map<Vertex, std::size_t> disc, low;
        std::unordered_set<Vertex> on_stack;
        std::stack<Vertex> st;
        std::vector<std::vector<Vertex>> sccs;
        std::size_t timer = 0;

        std::function<void(const Vertex&)> dfs_scc = [&](const Vertex& u) {
            disc[u] = low[u] = ++timer;
            st.push(u);
            on_stack.insert(u);

            for(const auto& [v, _] : g[u]) {
                if(!disc.contains(v)) {
                    dfs_scc(v);
                    low[u] = std::min(low[u], low[v]);
                }
                else if(on_stack.contains(v)) {
                    low[u] = std::min(low[u], disc[v]);
                }
            }

            if(low[u] == disc[u]) {
                std::vector<Vertex> comp;
                while(true) {
                    Vertex w = st.top();
                    st.pop();
                    on_stack.erase(w);
                    comp.push_back(w);
                    if(w == u) { break; }
                }
                sccs.push_back(std::move(comp));
            }
        };

        for(const auto& [u, _] : g()) {
            if(!disc.contains(u)) { dfs_scc(u); }
        }
        return sccs;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<std::vector<Vertex>> kosaraju_sharir(const Graph<Vertex, Weight>& g) {
        std::unordered_set<Vertex> vis;
        std::vector<Vertex> order;

        std::function<void(const Vertex&)> dfs1 = [&](const Vertex& u) {
            vis.insert(u);
            for(const auto& [v, _] : g[u]) {
                if(!vis.contains(v)) { dfs1(v); }
            }
            order.push_back(u);
        };

        for(const auto& [u, _] : g()) {
            if(!vis.contains(u)) { dfs1(u); }
        }

        std::unordered_map<Vertex, std::vector<Vertex>> rev;
        for(const auto& [u, adj_edges] : g()) {
            rev.try_emplace(u);
            for(const auto& [v, _] : adj_edges) {
                rev[v].push_back(u);
            }
        }

        vis.clear();
        std::vector<std::vector<Vertex>> sccs;

        std::function<void(const Vertex&, std::vector<Vertex>&)> dfs2 = [&](const Vertex& u, std::vector<Vertex>& comp) {
            vis.insert(u);
            comp.push_back(u);
            for(const auto& v : rev[u]) {
                if(!vis.contains(v)) { dfs2(v, comp); }
            }
        };

        for(auto it = order.rbegin(); it != order.rend(); ++it) {
            if(!vis.contains(*it)) {
                std::vector<Vertex> comp;
                dfs2(*it, comp);
                sccs.push_back(std::move(comp));
            }
        }
        return sccs;
    }
}
