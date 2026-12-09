#pragma once

#include<unordered_map>
#include<vector>
#include<cstddef>
#include<type_traits>
#include<queue>
#include<stack>
#include<unordered_set>

namespace graphs {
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

            void add_vertex(Vertex v) { _adj.insert({v, {}}); }

            void add_directed_edge(Vertex u, Vertex v, Weight w = Weight()) {
                if(!_adj.contains(u)) { add_vertex(u); }
                if(!_adj.contains(v)) { add_vertex(v); }
                _adj[u].push_back({v, w});
            }

            void add_edge(Vertex u, Vertex v, Weight w = Weight()) {
                add_directed_edge(u, v, w);
                add_directed_edge(v, u, w);
            }

            void remove_directed_edge(Vertex u, Vertex v) {
                if(_adj.contains(u)) {
                    for(auto it = _adj[u].begin(); it != _adj[u].end(); ++it) {
                        if(it->first == v) {
                            _adj[u].erase(it);
                            break;
                        }
                    }
                }
            }

            void remove_edge(Vertex u, Vertex v) {
                remove_directed_edge(u, v);
                remove_directed_edge(v, u);
            }

            void remove_vertex(Vertex v) {
                _adj.erase(v);

                for(auto& [vertex, edges] : _adj) {
                    for(auto it = edges.begin(); it != edges.end(); ++it) {
                        if(it->first == v) {
                            edges.erase(it);
                            break;
                        }
                    }
                }
            }

            std::size_t out_degree(Vertex v) { return _adj[v].size(); }

            std::size_t in_degree(Vertex v) {
                std::size_t indeg = 0;
                for(auto [vertex, edges] : _adj) {
                    if(vertex == v) { continue; }
                    for(auto [nbr, _]) {
                        if(nbr == v) {
                            indeg++;
                        }
                    }
                }

                return indeg;
            }

            std::unordered_map<Vertex, std::vector<std::pair<Vertex, Weight>>>& operator()() { return _adj; }

            std::vector<std::pair<Vertex, Weight>>& operator[](const Vertex& v) { return _adj[v]; }
    };

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Vertex> bfs(const Graph<Vertex, Weight>& g, const Vertex& start) {
        std::queue<Vertex> q;
        std::unordered_set<Vertex> vis;

        std::vector<Vertex> v;

        q.push(start);
        vis.insert(start);

        while(!q.empty()) {
            Vertex temp = q.front();
            q.pop();

            for(auto [nbr, _] : g[temp]) {
                if(!vis.contains(nbr)) {
                    vis.insert(nbr);
                    q.push(nbr);
                }
            }

            v.push_back(temp);
        }

        return v;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Vertex> dfs(const Graph<Vertex, Weight>& g, const Vertex& start) {
        std::stack<Vertex> st;
        std::unordered_set<Vertex> vis;
        std::vector<Vertex> v;

        st.push(start);

        while(!st.empty()) {
            Vertex temp = st.top();
            st.pop();

            if(vis.contains(temp)) { continue; }

            vis.insert(temp);
            v.push_back(temp);

            for(auto [nbr, _] : g[temp]) {
                st.push(nbr);
            }
        }

        return v;
    }

    template<typename Vertex, typename Weight = std::size_t>
    std::vector<Vertex> topological_sort(const Graph<Vertex, Weight>& g) {
        std::unordered_map<Vertex, std::size_t> indegs;
        std::vector<Vertex> v;

        for(auto [v, e] : g()) {
            indegs[v] = g.in_degree(v);
        }

        std::queue<Vertex> q;

        for(auto [v, deg] : indegs) {
            if(deg == 0) {
                q.push(v);
            }
        }

        while(!q.empty()) {
            Vertex temp = q.front();
            q.pop();

            v.push_back(temp);

            for(auto [nbr, _] : g[temp]) {
                indegs[nbr]--;
                if(indegs[nbr] == 0)  {
                    q.push(nbr);
                }
            }
        }

        return v;
    }
}