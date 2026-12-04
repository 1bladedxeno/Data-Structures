#pragma once
#include<cstddef>
#include<vector>
#include<stdexcept>
#include<queue>

namespace symboltables {
    namespace colors {
        constexpr bool RED = true;
        constexpr bool BLACK = false;
    }

    template<typename Key, typename Value>
    struct Node {
        std::size_t rank;
        std::size_t height;
        bool color;
        Key key;
        Value val;
        Node* right;
        Node* left;

        Node(Key _key = Key(), Value _value = Value(), bool _color = colors::BLACK) : rank(1), height(1), color(_color), key(_key), val(_value), right(nullptr), left(nullptr) {}
    };

    template<typename Key, typename Value>
    class binarysearchtree {
        Node* _root;

        void recursive_insert(Node* current) {
            if(current == nullptr) { return; }

            insert(current->key, current->val);
            recursive_insert(current->left);
            recursive_insert(current->right);
        }

        void recursive_delete(Node* current) {
            if(current == nullptr) { return; }

            recursive_delete(current->left);
            recursive_delete(current->right);
            delete current;
        }

        Node* min(Node* current) const {
            if(current->left == nullptr) {
                return current;
            }
            return min(current->left);
        }

        Node* max(Node* current) const {
            if(current->right == nullptr) {
                return current;
            }
            return max(current->right);
        }

        Node* search(Node* current, Key key) const {
            if(current == nullptr) {
                return nullptr;
            }

            if(key < current->key) {
                return search(current->left, key);
            }
            else if(key > current->key) {
                return search(current->right, key);
            }
            else {
                return current;
            }
        }

        Node* floor(Node* current, Key key, Node*& champ) const {
            if(current == nullptr) { return champ; }

            if(current->key == key) { return current; }
            else if(current->key > key) { return floor(current->left, key, champ); }
            else { return floor(current->right, key, current); }
        }

        Node* ceiling(Node* current, Key key, Node*& champ) const {
            if(current == nullptr) { return champ; }

            if(current->key == key) { return current; }
            else if(current->key < key) { return ceiling(current->left, key, champ); }
            else { return ceiling(current->right, key, current); }
        }

        Node* select(Node* current, std::size_t rank) const {
            if(current == nullptr) { return nullptr; }

            std::size_t l_rank = current->left == nullptr ? 0 : current->left->rank;

            if(rank < l_rank) { return select(current->left, rank); }
            else if(rank > l_rank) { return select(current->right, rank - l_rank - 1); }
            else { return current;}
        }

        std::size_t depth(Node* current) const {
            if(current == nullptr) { return 0; }

            std::size_t l_depth = depth(current->left);
            std::size_t r_depth = depth(current->right);

            return 1 + (l_depth > r_depth ? l_depth : r_depth);            
        }

        void inorder_sort(Node* current, std::vector<std::pair<Key, Value>>& vec) {
            if(current == nullptr) { return; }

            inorder_sort(current->left, vec);
            vec.push_back(std::pair<Key, Value>(current->key, current->val));
            inorder_sort(current->right, vec);
        }

        void levelorder_sort(Node* current, std::vector<std::pair<Key, Value>>& vec) {
            if(current == nullptr) { return; }

            std::queue<Node*> q;
            q.push(current);

            while(!q.empty()) {
                Node* temp = q.front();
                q.pop();

                vec.push_back(std::pair<Key, Value>(temp->key, temp->val));
                if(temp->left != nullptr) { q.push(temp->left); }
                if(temp->right != nullptr) { q.push(temp->right); }
            }
        }

        Node* removeMin(Node* current) {
            if(current->left == nullptr) {
                Node* ret = current->right;
                delete current;
                return ret;
            }

            current->left = removeMin(current->left);
            current->rank--;
            return current;
        }

        Node* remove(Node* current, Key key) {
            if(current == nullptr) { throw std::out_of_range("out of bounds"); }

            if(current->key > key) { current->left = remove(current->left, key); }
            else if(current->key < key) { current->right = remove(current->right, key); }
            
            Node* successor = min(current->right);
            std::swap(current->key, successor->key);
            std::swap(current->val, successor->val);

            current->rank--;
            return current;
        }

        public:
            binarysearchtree() : _root(nullptr) {}

            binarysearchtree(const binarysearchtree& other) { recursive_insert(other._root); }

            binarysearchtree(binarysearchtree&& other) : _root(other._root) noexcept {
                other._root = nullptr;
            }

            binarysearchtree& operator=(const binarysearchtree& other) {
                if(this != &other) {
                    recursive_insert(other._root);
                }
                return *this;
            }

            binarysearchtree& operator=(binarysearchtree&& other) noexcept {
                if(this != &other) {
                    _root = other._root;

                    other._root = nullptr;
                }
                return *this;
            }

            ~binarysearchtree() {
                recursive_delete(_root);
            }

            /// @brief inserts a new value in the binary search tree, updates if the key is same
            void insert(Key key, Value val) {
                Node* current = _root;
                while(current != nullptr) {
                    if(key > current->key) {
                        current->rank++;
                        current = current->right;
                    }
                    else if(key < current->key) {
                        current->rank++;
                        current = current->left;
                    }
                    else {
                        current->val = val;
                        return;
                    }
                }
                Node* temp = new Node(key, val);
                current = temp;
            }

            /// @brief removes the minimum key permanently from the tree
            void removeMin() {
                if(empty()) { throw std::out_of_range("empty tree"); }

                _root = removeMin(_root);
            }

            /// @brief removes the key permanently from the tree
            void remove(Key key) { _root = remove(_root, key); }

            /// @brief returns the value at the provided key
            Value search(Key key) const {
                Node* current = search(_root, key);

                if(current == nullptr) { throw std::out_of_range("out of bounds"); }

                return current->val;
            }

            /// @brief total number of nodes of the search tree
            std::size_t size() const { return _root == nullptr ? 0 : _root->rank; }
            
            /// @brief the depth of the tree
            std::size_t depth() const { return _root == nullptr ? 0 : depth(_root); }

            /// @brief returns the rank of the given key in the tree
            std::size_t rank(Key key) const {
                Node* ret = search(_root, key);

                if(ret == nullptr) { throw std::out_of_range("out of bounds"); }

                return ret->rank;
            }

            /// @brief returns a sorted vector of the binary search tree
            std::vector<std::pair<Key, Value>> sorted() const {
                std::vector<std::pair<Key, Value>> vec;
                inorder_sort(_root, vec);
                return vec;
            }

            /// @brief returns the key and value according to rank
            std::pair<Key, Value> select(std::size_t rank) const {
                if(rank >= size()) { throw std::out_of_range("out of bounds"); }

                Node* ret = select(_root, rank);

                if(ret == nullptr) { throw std::out_of_range("out of bounds"); }

                return std::pair<Key, Value>(ret->key, ret->val);
            }

            /// @brief returns the closest lesser key and value to the given key
            std::pair<Key, Value> floor(Key key) const {
                Node* champ = floor(_root, key, nullptr);

                if(champ == nullptr) { throw std::out_of_range("out of bounds"); }

                return std::pair<Key, Value>(champ->key, champ->val);
            }

            /// @brief returns the closest greater key and value to the given key
            std::pair<Key, Value> ceiling(Key key) const {
                Node* champ = ceiling(_root, key, nullptr);

                if(champ == nullptr) { throw std::out_of_range("out of bounds"); }

                return std::pair<Key, Value>(champ->key, champ->val);
            }

            bool empty() const { return _root == nullptr; }

            std::pair<Key, Value> min() const {
                Node* ret = min(_root);
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            std::pair<Key, Value> max() const {
                Node* ret = max(_root);
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            Value operator[](Key key) const { return search(key); }

            std::pair<Key, Value> operator[](std::size_t rank) const { return select(rank); }

            /// @brief returns a level order sorted vector of the binary search tree
            std::vector<std::pair<Key, Value>> levelorder_sort() {
                std::vector<std::pair<Key, Value>> vec;
                levelorder_sort(_root, vec);
                return vec;
            }

            /// @brief returns the const root to iterate
            Node* root() const { return _root; }
    };

    
}
