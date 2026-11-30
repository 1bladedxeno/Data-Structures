#pragma once
#include<cstddef>
#include<vector>

namespace symboltables {
    template<typename Key, typename Value>
    struct Node {
        std::size_t rank;
        Key key;
        Value val;
        Node* right;
        Node* left;

        Node(Key key = Key(), Value value = Value()) : key(key), val(value), right(nullptr), left(nullptr) {}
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

        void recursive_delete(Node* current);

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
            return min(current->right);
        }

        public:
            binarysearchtree() : _root(nullptr) {}

            binarysearchtree(const binarysearchtree& other) {
                recursive_insert(other._root);
            }

            binarysearchtree(binarysearchtree&& other) : _root(other.root) noexcept {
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
                    root = other._root;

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
                        current->val = value;
                        return;
                    }
                }
                Node* temp = new Node(key, val);
                current = temp;
            }

            /// @brief removes the key permanently from the tree
            void remove(Key key);

            /// @brief returns the value at the provided key
            Value search(Key key) const;

            /// @brief total number of nodes of the search tree
            std::size_t size() const { return root->rank; }
            
            /// @brief the depth of the tree
            std::size_t depth() const;

            /// @brief returns the rank of the given key in the tree
            std::size_t rank(Key key) const;

            /// @brief returns a sorted vector of the binary search tree
            std::vector<std::pair<Key, Value>> sorted() const;

            /// @brief returns the key and value according to rank
            std::pair<Key, Value> select(std::size_t rank) const;

            /// @brief returns the closest lesser key and value to the given key
            std::pair<Key, Value> floor(Key key) const;

            /// @brief returns the closest greater key and value to the given key
            std::pair<Key, Value> ceiling(Key key) const;

            bool empty() const { return root->rank == 0; }

            std::pair<Key, Value> min() const {
                Node* ret = min(root);
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            std::pair<Key, Value> max() const {
                Node* ret = max(root);
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            Value operator[](std::size_t index) const;

            /// @brief returns a level order sorted vector of the binary search tree
            std::vector<std::pair<Key, Value>> inorder_sort();

            /// @brief returns the const root to iterate
            Node* root() const { return node; }
    };
}
