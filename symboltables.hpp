#pragma once
#include<cstddef>
#include<vector>
#include<stdexcept>
#include<queue>
#include<algorithm>
#include<utility>
#include<type_traits>

namespace symboltables {
    namespace colors {
        constexpr bool RED = true;
        constexpr bool BLACK = false;
    }

    template<typename Key, typename Value>
    struct Node {
        std::size_t size;
        int height;
        bool color;
        Key key;
        Value val;
        Node* right;
        Node* left;

        Node(Key _key = Key(), Value _value = Value(), bool _color = colors::BLACK) : size(1), height(0), color(_color), key(_key), val(_value), right(nullptr), left(nullptr) {}

        bool isRed() {
            return color == colors::RED;
        }
    };

    template<typename Key, typename Value>
    class binarysearchtree {
        using Node = symboltables::Node<Key, Value>;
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

        void insert(Node*& current, Key key, Value val) {
            if(current == nullptr) {
                current = new Node(key, val);
                return;
            }

            if(current->key > key) {
                insert(current->left, key, val);
            }
            else if(current->key < key) {
                insert(current->right, key, val);
            }
            else {
                current->val = val;
            }

            current->size = 1 + size(current->left) + size(current->right);
        }

        Node* min(Node* current) const {
            if(current == nullptr) { return nullptr; }
            if(current->left == nullptr) { return current; }

            return min(current->left);
        }

        Node* max(Node* current) const {
            if(current == nullptr) { return nullptr; }
            if(current->right == nullptr) { return current; }

            return max(current->right);
        }

        std::size_t update_height(Node* current) {
            if(current == nullptr) { return 0; }
            if(current->left == nullptr && current->right == nullptr) {
                current->height = 0;
                return 0;
            }

            if(current->left == nullptr) {
                current->height = 1 + update_height(current->right);
            }
            else if(current->right == nullptr) {
                current->height = 1 + update_height(current->left);
            }
            else {
                current->height = 1 + std::max(update_height(current->left), update_height(current->right));
            }

            return current->height;
        }

        Node* search(Node* current, Key key) const {
            if(current == nullptr) { return nullptr; }

            if(current->key > key) { return search(current->left, key); }
            else if(current->key < key) { return search(current->right, key); }
            else { return current; }
        }

        std::size_t size(Node* current) const { return current == nullptr ? 0 : current->size; }

        std::size_t rank(Node* current, Key key) const {
            if(current == nullptr) { return 0; }

            if(current->key > key) { return rank(current->left, key); }
            if(current->key < key) { return 1 + size(current->left) + rank(current->right, key); }
            else { return size(current->left); }
        }

        Node* select(Node* current, std::size_t rank) const {
            if(current == nullptr) { return nullptr; }

            std::size_t t = size(current->left);

            if(t > rank) { return select(current->left, rank); }
            if(t < rank) { return select(current->right, rank - t - 1); }
            return current;
        }

        Node* floor(Node* current, Key key, Node* champ) const {
            if(current == nullptr) { return champ; }

            if(current->key > key) { return floor(current->left, key, champ); }
            if(current->key < key) { return floor(current->right, key, current); }
            
            return current;
        }

        Node* ceiling(Node* current, Key key, Node* champ) const {
            if(current == nullptr) { return champ; }

            if(current->key > key) { return ceiling(current->left, key, current); }
            if(current->key < key) { return ceiling(current->right, key, champ); }
            
            return current;
        }

        void inorder_sort(Node* current, std::vector<std::pair<Key, Value>>& vec) const {
            if(current == nullptr) { return; }

            inorder_sort(current->left, vec);
            vec.push_back({current->key, current->val});
            inorder_sort(current->right, vec);
        }

        void levelorder_sort(Node* current, std::vector<std::pair<Key, Value>>& vec) const {
            if(current == nullptr) { return; }

            std::queue<Node*> q;
            q.push(current);

            while(!q.empty()) {
                Node* temp = q.front();
                q.pop();

                vec.push_back({temp->key, temp->val});

                if(temp->left) { q.push(temp->left); }
                if(temp->right) { q.push(temp->right); }
            }
        }

        Node* removeMin(Node* current) {
            if(current->left == nullptr) {
                Node* right = current->right;
                delete current;
                return right;
            }

            current->left = removeMin(current->left);
            current->size = 1 + size(current->left) + size(current->right);

            return current;
        }

        Node* remove(Node* current, Key key) {
            if(current == nullptr) { throw std::out_of_range("empty tree"); }

            if(current->key > key) { current->left = remove(current->left, key); }
            else if(current->key < key) { current->right = remove(current->right, key); }
            else {
                if(current->right == nullptr || current->left == nullptr) {
                    Node* ch = current->right == nullptr ? current->left : current->right;
                    delete current;
                    return ch;
                }

                Node* best = min(current->right);
                std::swap(current->key, best->key);
                std::swap(current->val, best->val);
                current->right = removeMin(current->right);
            }

            current->size = 1 + size(current->left) + size(current->right);
            return current;
        }

        public:
            binarysearchtree() : _root(nullptr) {}

            binarysearchtree(const binarysearchtree& other) : _root(nullptr) { recursive_insert(other._root); }

            binarysearchtree(binarysearchtree&& other) noexcept : _root(other._root) {
                other._root = nullptr;
            }

            binarysearchtree& operator=(const binarysearchtree& other) {
                if(this != &other) {
                    recursive_delete(_root);
                    _root = nullptr;
                    recursive_insert(other._root);
                }
                return *this;
            }

            binarysearchtree& operator=(binarysearchtree&& other) noexcept {
                if(this != &other) {
                    recursive_delete(_root);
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
                insert(_root, key, val);

                update_height(_root);
            }

            /// @brief removes the minimum key permanently from the tree
            void removeMin() {
                if(empty()) { throw std::out_of_range("empty tree"); }

                _root = removeMin(_root);
                update_height(_root);
            }

            /// @brief removes the key permanently from the tree
            void remove(Key key) {
                _root = remove(_root, key);
                update_height(_root);
            }

            /// @brief returns the value at the provided key
            Value search(Key key) const {
                Node* current = search(_root, key);

                if(current == nullptr) { throw std::out_of_range("out of bounds"); }

                return current->val;
            }

            /// @brief total number of nodes of the search tree
            std::size_t size() const { return size(_root); }
            
            /// @brief the height of the tree
            int height() const { return _root == nullptr ? -1 : _root->height; }

            /// @brief returns the rank of the given key in the tree
            std::size_t rank(Key key) const {
                return rank(_root, key);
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
                if(ret == nullptr) { throw std::out_of_range("empty tree"); }
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            std::pair<Key, Value> max() const {
                Node* ret = max(_root);
                if(ret == nullptr) { throw std::out_of_range("empty tree"); }
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            Value operator[](Key key) const { return search(key); }

            template<typename T = Key, typename = typename std::enable_if<!std::is_same<T, std::size_t>::value>::type>
            std::pair<Key, Value> operator[](std::size_t rank) const { return select(rank); }

            /// @brief returns a level order sorted vector of the binary search tree
            std::vector<std::pair<Key, Value>> levelorder_sort() const {
                std::vector<std::pair<Key, Value>> vec;
                levelorder_sort(_root, vec);
                return vec;
            }

            /// @brief returns the const root to iterate
            Node* root() const { return _root; }
    };

    template<typename Key, typename Value>
    class AVLtree {
        using Node = symboltables::Node<Key, Value>;
        Node* _root;

        int height(Node* current) const { return current == nullptr ? -1 : current->height; }

        int balance_factor(Node* current) const {
            return height(current->left) - height(current->right);
        }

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

        int update_height(Node* current) {
            if(current == nullptr) { return -1; }
            current->height = 1 + std::max(height(current->left), height(current->right));
            return current->height;
        }

        Node* rotateRight(Node* current) {
            Node* left = current->left;
            Node* bet = left->right;

            left->right = current;
            current->left = bet;

            update_height(current);
            update_height(left);
            current->size = 1 + size(current->left) + size(current->right);
            left->size = 1 + size(left->left) + size(left->right);

            return left;
        }

        Node* rotateLeft(Node* current) {
            Node* right = current->right;
            Node* bet = right->left;

            right->left = current;
            current->right = bet;

            update_height(current);
            update_height(right);
            current->size = 1 + size(current->left) + size(current->right);
            right->size = 1 + size(right->left) + size(right->right);

            return right;
        }

        Node* rebalance(Node* current) {
            update_height(current);
            int bf = balance_factor(current);

            if(bf > 1) {
                if(balance_factor(current->left) < 0) { current->left = rotateLeft(current->left); }
                return rotateRight(current);
            }
            if(bf < -1) {
                if(balance_factor(current->right) > 0) { current->right = rotateRight(current->right); }
                return rotateLeft(current);
            }

            return current;
        }

        Node* insert(Node*& current, Key key, Value val) {
            if(current == nullptr) {
                current = new Node(key, val);
                return current;
            }

            if(current->key > key) {
                current->left = insert(current->left, key, val);
            }
            else if(current->key < key) {
                current->right = insert(current->right, key, val);
            }
            else {
                current->val = val;
            }

            current->size = 1 + size(current->left) + size(current->right);

            return rebalance(current);
        }

        Node* min(Node* current) const {
            if(current == nullptr) { return nullptr; }
            if(current->left == nullptr) { return current; }

            return min(current->left);
        }

        Node* max(Node* current) const {
            if(current == nullptr) { return nullptr; }
            if(current->right == nullptr) { return current; }

            return max(current->right);
        }

        Node* search(Node* current, Key key) const {
            if(current == nullptr) { return nullptr; }

            if(current->key > key) { return search(current->left, key); }
            else if(current->key < key) { return search(current->right, key); }
            else { return current; }
        }

        std::size_t size(Node* current) const { return current == nullptr ? 0 : current->size; }

        std::size_t rank(Node* current, Key key) const {
            if(current == nullptr) { return 0; }

            if(current->key > key) { return rank(current->left, key); }
            if(current->key < key) { return 1 + size(current->left) + rank(current->right, key); }
            else { return size(current->left); }
        }

        Node* select(Node* current, std::size_t rank) const {
            if(current == nullptr) { return nullptr; }

            std::size_t t = size(current->left);

            if(t > rank) { return select(current->left, rank); }
            if(t < rank) { return select(current->right, rank - t - 1); }
            return current;
        }

        Node* floor(Node* current, Key key, Node* champ) const {
            if(current == nullptr) { return champ; }

            if(current->key > key) { return floor(current->left, key, champ); }
            if(current->key < key) { return floor(current->right, key, current); }
            
            return current;
        }

        Node* ceiling(Node* current, Key key, Node* champ) const {
            if(current == nullptr) { return champ; }

            if(current->key > key) { return ceiling(current->left, key, current); }
            if(current->key < key) { return ceiling(current->right, key, champ); }
            
            return current;
        }

        void inorder_sort(Node* current, std::vector<std::pair<Key, Value>>& vec) const {
            if(current == nullptr) { return; }

            inorder_sort(current->left, vec);
            vec.push_back({current->key, current->val});
            inorder_sort(current->right, vec);
        }

        void levelorder_sort(Node* current, std::vector<std::pair<Key, Value>>& vec) const {
            if(current == nullptr) { return; }

            std::queue<Node*> q;
            q.push(current);

            while(!q.empty()) {
                Node* temp = q.front();
                q.pop();

                vec.push_back({temp->key, temp->val});

                if(temp->left) { q.push(temp->left); }
                if(temp->right) { q.push(temp->right); }
            }
        }

        Node* removeMin(Node* current) {
            if(current->left == nullptr) {
                Node* right = current->right;
                delete current;
                return right;
            }

            current->left = removeMin(current->left);
            current->size = 1 + size(current->left) + size(current->right);

            return rebalance(current);
        }

        Node* remove(Node* current, Key key) {
            if(current == nullptr) { throw std::out_of_range("empty tree"); }

            if(current->key > key) { current->left = remove(current->left, key); }
            else if(current->key < key) { current->right = remove(current->right, key); }
            else {
                if(current->right == nullptr || current->left == nullptr) {
                    Node* ch = current->right == nullptr ? current->left : current->right;
                    delete current;
                    return ch;
                }

                Node* best = min(current->right);
                std::swap(current->key, best->key);
                std::swap(current->val, best->val);
                current->right = removeMin(current->right);
            }

            current->size = 1 + size(current->left) + size(current->right);

            return rebalance(current);
        }

        public:
            AVLtree() : _root(nullptr) {}

            AVLtree(const AVLtree& other) : _root(nullptr) { recursive_insert(other._root); }

            AVLtree(AVLtree&& other) noexcept : _root(other._root) {
                other._root = nullptr;
            }

            AVLtree& operator=(const AVLtree& other) {
                if(this != &other) {
                    recursive_delete(_root);
                    _root = nullptr;
                    recursive_insert(other._root);
                }
                return *this;
            }

            AVLtree& operator=(AVLtree&& other) noexcept {
                if(this != &other) {
                    recursive_delete(_root);
                    _root = other._root;

                    other._root = nullptr;
                }
                return *this;
            }

            ~AVLtree() {
                recursive_delete(_root);
            }

            /// @brief inserts a new value in the binary search tree, updates if the key is same
            void insert(Key key, Value val) {
                _root = insert(_root, key, val);

                update_height(_root);
            }

            /// @brief removes the minimum key permanently from the tree
            void removeMin() {
                if(empty()) { throw std::out_of_range("empty tree"); }

                _root = removeMin(_root);
                update_height(_root);
            }

            /// @brief removes the key permanently from the tree
            void remove(Key key) {
                _root = remove(_root, key);
                update_height(_root);
            }

            /// @brief returns the value at the provided key
            Value search(Key key) const {
                Node* current = search(_root, key);

                if(current == nullptr) { throw std::out_of_range("out of bounds"); }

                return current->val;
            }

            /// @brief total number of nodes of the search tree
            std::size_t size() const { return size(_root); }
            
            /// @brief the height of the tree
            int height() const { return height(_root); }

            /// @brief returns the rank of the given key in the tree
            std::size_t rank(Key key) const {
                return rank(_root, key);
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
                if(ret == nullptr) { throw std::out_of_range("empty tree"); }
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            std::pair<Key, Value> max() const {
                Node* ret = max(_root);
                if(ret == nullptr) { throw std::out_of_range("empty tree"); }
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            Value operator[](Key key) const { return search(key); }

            template<typename T = Key, typename = typename std::enable_if<!std::is_same<T, std::size_t>::value>::type>
            std::pair<Key, Value> operator[](std::size_t rank) const { return select(rank); }

            /// @brief returns a level order sorted vector of the binary search tree
            std::vector<std::pair<Key, Value>> levelorder_sort() const {
                std::vector<std::pair<Key, Value>> vec;
                levelorder_sort(_root, vec);
                return vec;
            }

            /// @brief returns the const root to iterate
            Node* root() const { return _root; }
    };

    template<typename Key, typename Value>
    class redblacktree {
        using Node = symboltables::Node<Key, Value>;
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

        bool isRed(Node* current) const {
            return current == nullptr ? false : current->isRed();
        }

        void flipColors(Node* current) {
            if(!isRed(current) && isRed(current->right) && isRed(current->left)) {
                current->color = colors::RED;
                current->right->color = colors::BLACK;
                current->left->color = colors::BLACK;
            }
        }

        Node* rotateLeft(Node* current) {
            if(isRed(current->right)) {
                Node* right = current->right;
                current->right = right->left;
                right->left = current;
                right->color = current->color;
                current->color = colors::RED;
                right->size = current->size;
                current->size = 1 + size(current->left) + size(current->right);
                return right;
            }
            return current;
        }

        Node* rotateRight(Node* current) {
            if(isRed(current->left)) {
                Node* left = current->left;
                current->left = left->right;
                left->right = current;
                left->color = current->color;
                current->color = colors::RED;
                left->size = current->size;
                current->size = 1 + size(current->left) + size(current->right);
                return left;
            }
            return current;
        }

        Node* insert(Node*& current, Key key, Value val) {
            if(current == nullptr) {
                current = new Node(key, val, colors::RED);
                return current;
            }

            if(current->key > key) {
                current->left = insert(current->left, key, val);
            }
            else if(current->key < key) {
                current->right = insert(current->right, key, val);
            }
            else {
                current->val = val;
            }

            current->size = 1 + size(current->left) + size(current->right);

            if(isRed(current->right) && !isRed(current->left)) { current = rotateLeft(current); }
            if(isRed(current->left) && isRed(current->left->left)) { current = rotateRight(current); }
            if(isRed(current->right) && isRed(current->left)) { flipColors(current); }

            return current;
        }

        Node* min(Node* current) const {
            if(current == nullptr) { return nullptr; }
            if(current->left == nullptr) { return current; }

            return min(current->left);
        }

        Node* max(Node* current) const {
            if(current == nullptr) { return nullptr; }
            if(current->right == nullptr) { return current; }

            return max(current->right);
        }

        std::size_t update_height(Node* current) {
            if(current == nullptr) { return 0; }
            if(current->left == nullptr && current->right == nullptr) {
                current->height = 0;
                return 0;
            }

            if(current->left == nullptr) {
                current->height = 1 + update_height(current->right);
            }
            else if(current->right == nullptr) {
                current->height = 1 + update_height(current->left);
            }
            else {
                current->height = 1 + std::max(update_height(current->left), update_height(current->right));
            }

            return current->height;
        }

        Node* search(Node* current, Key key) const {
            if(current == nullptr) { return nullptr; }

            if(current->key > key) { return search(current->left, key); }
            else if(current->key < key) { return search(current->right, key); }
            else { return current; }
        }

        std::size_t size(Node* current) const { return current == nullptr ? 0 : current->size; }

        std::size_t rank(Node* current, Key key) const {
            if(current == nullptr) { return 0; }

            if(current->key > key) { return rank(current->left, key); }
            if(current->key < key) { return 1 + size(current->left) + rank(current->right, key); }
            else { return size(current->left); }
        }

        Node* select(Node* current, std::size_t rank) const {
            if(current == nullptr) { return nullptr; }

            std::size_t t = size(current->left);

            if(t > rank) { return select(current->left, rank); }
            if(t < rank) { return select(current->right, rank - t - 1); }
            return current;
        }

        Node* floor(Node* current, Key key, Node* champ) const {
            if(current == nullptr) { return champ; }

            if(current->key > key) { return floor(current->left, key, champ); }
            if(current->key < key) { return floor(current->right, key, current); }
            
            return current;
        }

        Node* ceiling(Node* current, Key key, Node* champ) const {
            if(current == nullptr) { return champ; }

            if(current->key > key) { return ceiling(current->left, key, current); }
            if(current->key < key) { return ceiling(current->right, key, champ); }
            
            return current;
        }

        void inorder_sort(Node* current, std::vector<std::pair<Key, Value>>& vec) const {
            if(current == nullptr) { return; }

            inorder_sort(current->left, vec);
            vec.push_back({current->key, current->val});
            inorder_sort(current->right, vec);
        }

        void levelorder_sort(Node* current, std::vector<std::pair<Key, Value>>& vec) const {
            if(current == nullptr) { return; }

            std::queue<Node*> q;
            q.push(current);

            while(!q.empty()) {
                Node* temp = q.front();
                q.pop();

                vec.push_back({temp->key, temp->val});

                if(temp->left) { q.push(temp->left); }
                if(temp->right) { q.push(temp->right); }
            }
        }

        Node* removeMin(Node* current) {
            if(current->left == nullptr) {
                Node* right = current->right;
                delete current;
                return right;
            }

            current->left = removeMin(current->left);
            current->size = 1 + size(current->left) + size(current->right);

            return current;
        }

        Node* remove(Node* current, Key key) {
            if(current == nullptr) { throw std::out_of_range("empty tree"); }

            if(current->key > key) { current->left = remove(current->left, key); }
            else if(current->key < key) { current->right = remove(current->right, key); }
            else {
                if(current->right == nullptr || current->left == nullptr) {
                    Node* ch = current->right == nullptr ? current->left : current->right;
                    delete current;
                    return ch;
                }

                Node* best = min(current->right);
                std::swap(current->key, best->key);
                std::swap(current->val, best->val);
                current->right = removeMin(current->right);
            }

            current->size = 1 + size(current->left) + size(current->right);
            return current;
        }

        public:
            redblacktree() : _root(nullptr) {}

            redblacktree(const redblacktree& other) : _root(nullptr) { recursive_insert(other._root); }

            redblacktree(redblacktree&& other) noexcept : _root(other._root) {
                other._root = nullptr;
            }

            redblacktree& operator=(const redblacktree& other) {
                if(this != &other) {
                    recursive_delete(_root);
                    _root = nullptr;
                    recursive_insert(other._root);
                }
                return *this;
            }

            redblacktree& operator=(redblacktree&& other) noexcept {
                if(this != &other) {
                    recursive_delete(_root);
                    _root = other._root;

                    other._root = nullptr;
                }
                return *this;
            }

            ~redblacktree() {
                recursive_delete(_root);
            }

            /// @brief inserts a new value in the binary search tree, updates if the key is same
            void insert(Key key, Value val) {
                insert(_root, key, val);
                _root->color = colors::BLACK;

                update_height(_root);
            }

            /// @brief removes the minimum key permanently from the tree
            void removeMin() {
                if(empty()) { throw std::out_of_range("empty tree"); }

                _root = removeMin(_root);
                update_height(_root);
            }

            /// @brief removes the key permanently from the tree
            void remove(Key key) {
                _root = remove(_root, key);
                update_height(_root);
            }

            /// @brief returns the value at the provided key
            Value search(Key key) const {
                Node* current = search(_root, key);

                if(current == nullptr) { throw std::out_of_range("out of bounds"); }

                return current->val;
            }

            /// @brief total number of nodes of the search tree
            std::size_t size() const { return size(_root); }
            
            /// @brief the height of the tree
            int height() const { return _root == nullptr ? -1 : _root->height; }

            /// @brief returns the rank of the given key in the tree
            std::size_t rank(Key key) const {
                return rank(_root, key);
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
                if(ret == nullptr) { throw std::out_of_range("empty tree"); }
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            std::pair<Key, Value> max() const {
                Node* ret = max(_root);
                if(ret == nullptr) { throw std::out_of_range("empty tree"); }
                std::pair<Key, Value> send(ret->key, ret->val);
                return send;
            }

            Value operator[](Key key) const { return search(key); }

            template<typename T = Key, typename = typename std::enable_if<!std::is_same<T, std::size_t>::value>::type>
            std::pair<Key, Value> operator[](std::size_t rank) const { return select(rank); }

            /// @brief returns a level order sorted vector of the binary search tree
            std::vector<std::pair<Key, Value>> levelorder_sort() const {
                std::vector<std::pair<Key, Value>> vec;
                levelorder_sort(_root, vec);
                return vec;
            }

            /// @brief returns the const root to iterate
            Node* root() const { return _root; }
    };
}
