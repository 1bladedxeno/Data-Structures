#pragma once

#include<cstddef>
#include<optional>
#include<stdexcept>

namespace linkedlist {
    template<typename T>
    struct fNode {
        T data;
        fNode* next;

        fNode(const T& _data) : data(_data), next(nullptr) {}
    };

    template<typename T>
    struct dNode {
        T data;
        dNode* next;
        dNode* prev;

        dNode(const T& _data, dNode* _prev = nullptr) : data(_data), next(nullptr), prev(_prev) {}
    };

    template<typename T>
    class forward {
        fNode<T>* _head;
        std::size_t _size;

        public:
            forward() : _head(nullptr), _size(0) {}

            ~forward() {
                while(_head != nullptr) {
                    fNode<T>* next = _head->next;
                    delete _head;
                    _head = next;
                }
                _size = 0;
                _head = nullptr;
            }

            forward(const forward& other) : _head(nullptr), _size(other._size) {
                fNode<T>* curr = other._head;
                fNode<T>* ins = _head;
                while(curr != nullptr) {
                    fNode<T>* newNode = new fNode<T>(curr->data);
                    if(_head == nullptr) {
                        _head = newNode;
                        ins = _head;
                    }
                    else {
                        ins->next = newNode;
                        ins = ins->next;
                    }
                    curr = curr->next;
                }
            }

            forward& operator=(const forward& other) {
                if(this != &other) {
                    if(_head != nullptr) {
                        while(_head != nullptr) {
                            fNode<T>* next = _head->next;
                            delete _head;
                            _head = next;
                        }
                    }
                    _head = nullptr;
                    _size = other._size;

                    fNode<T>* curr = other._head;
                    fNode<T>* ins = _head;
                    while(curr != nullptr) {
                        fNode<T>* newNode = new fNode<T>(curr->data);
                        if(_head == nullptr) {
                            _head = newNode;
                            ins = _head;
                        }
                        else {
                            ins->next = newNode;
                            ins = ins->next;
                        }
                        curr = curr->next;
                    }
                }

                return *this;
            }

            forward(forward&& other) noexcept : _head(other._head), _size(other._size) {
                other._head = nullptr;
                other._size = 0;
            }

            forward& operator=(forward&& other) noexcept {
                if(this != &other) {
                    if(_head != nullptr) {
                        while(_head != nullptr) {
                            fNode<T>* next = _head->next;
                            delete _head;
                            _head = next;
                        }
                    }
                    _head = other._head;
                    _size = other._size;

                    other._head = nullptr;
                    other._size = 0;
                }

                return *this;
            }

            void push_front(const T& data) {
                fNode<T>* newNode = new fNode<T>(data);
                newNode->next = _head;
                _head = newNode;
                ++_size;
            }

            void push_back(const T& data) {
                fNode<T>* newNode = new fNode<T>(data);
                if(_head == nullptr) {
                    _head = newNode;
                }
                else {
                    fNode<T>* curr = _head;
                    while(curr->next != nullptr) {
                        curr = curr->next;
                    }
                    curr->next = newNode;
                }
                ++_size;
            }

            std::size_t size() const { return _size; }

            void pop_front() {
                if(_head == nullptr) { throw std::out_of_range("out of bounds"); }
                fNode<T>* temp = _head;
                _head = _head->next;
                delete temp;
                --_size;
            }

            void pop_back() {
                if(_head == nullptr) { throw std::out_of_range("out of bounds"); }
                if(_head->next == nullptr) {
                    delete _head;
                    _head = nullptr;
                }
                else {
                    fNode<T>* curr = _head;
                    while(curr->next->next != nullptr) {
                        curr = curr->next;
                    }
                    delete curr->next;
                    curr->next = nullptr;
                }
                --_size;
            }

            std::optional<std::size_t> find(const T& data) const {
                fNode<T>* curr = _head;
                std::size_t index = 0;
                while(curr != nullptr) {
                    if(curr->data == data) { return index; }
                    curr = curr->next;
                    ++index;
                }
                return std::nullopt;
            }

            void erase(std::size_t index) {
                if(index >= _size) { throw std::out_of_range("out of bounds"); }
                if(index == 0) {
                    pop_front();
                    return;
                }
                fNode<T>* curr = _head;
                for(std::size_t i = 0; i < index - 1; ++i) {
                    curr = curr->next;
                }
                fNode<T>* temp = curr->next;
                curr->next = temp->next;
                delete temp;
                --_size;
            }

            T& operator[](std::size_t index) {
                if(index >= _size) { throw std::out_of_range("out of bounds"); }
                fNode<T>* curr = _head;
                for(std::size_t i = 0; i < index; ++i) {
                    curr = curr->next;
                }
                return curr->data;
            }

            T operator[](std::size_t index) const {
                if(index >= _size) { throw std::out_of_range("out of bounds"); }
                fNode<T>* curr = _head;
                for(std::size_t i = 0; i < index; ++i) {
                    curr = curr->next;
                }
                return curr->data;
            }

            fNode<T>* head() const { return _head; }
    };

    template<typename T>
    class doubly {
        dNode<T>* _head;
        dNode<T>* _tail;
        std::size_t _size;

        public:
            doubly() : _head(nullptr), _tail(nullptr), _size(0) {}

            ~doubly() {
                while(_head != nullptr) {
                    dNode<T>* next = _head->next;
                    delete _head;
                    _head = next;
                }
                _tail = nullptr;
                _size = 0;
            }

            doubly(const doubly& other) : _head(nullptr), _tail(nullptr), _size(0) {
                dNode<T>* curr = other._head;
                while(curr != nullptr) {
                    push_back(curr->data);
                    curr = curr->next;
                }
            }

            doubly& operator=(const doubly& other) {
                if(this != &other) {
                    while(_head != nullptr) {
                        dNode<T>* next = _head->next;
                        delete _head;
                        _head = next;
                    }
                    _tail = nullptr;
                    _size = 0;

                    dNode<T>* curr = other._head;
                    while(curr != nullptr) {
                        push_back(curr->data);
                        curr = curr->next;
                    }
                }

                return *this;
            }

            doubly(doubly&& other) noexcept : _head(other._head), _tail(other._tail), _size(other._size) {
                other._head = nullptr;
                other._tail = nullptr;
                other._size = 0;
            }

            doubly& operator=(doubly&& other) noexcept {
                if(this != &other) {
                    while(_head != nullptr) {
                        dNode<T>* next = _head->next;
                        delete _head;
                        _head = next;
                    }
                    _head = nullptr;
                    _tail = nullptr;
                    _size = 0;

                    _head = other._head;
                    _tail = other._tail;
                    _size = other._size;

                    other._head = nullptr;
                    other._tail = nullptr;
                    other._size = 0;
                }

                return *this;
            }

            void push_front(const T& data) {
                dNode<T>* newNode = new dNode<T>(data);
                if(_head == nullptr) {
                    _head = newNode;
                    _tail = newNode;
                }
                else {
                    newNode->next = _head;
                    _head->prev = newNode;
                    _head = newNode;
                }
                ++_size;
            }

            void push_back(const T& data) {
                dNode<T>* newNode = new dNode<T>(data);
                if(_tail == nullptr) {
                    _head = newNode;
                    _tail = newNode;
                }
                else {
                    newNode->prev = _tail;
                    _tail->next = newNode;
                    _tail = newNode;
                }
                ++_size;
            }

            void pop_front() {
                if(_head == nullptr) { throw std::out_of_range("out of bounds"); }
                dNode<T>* temp = _head;
                _head = _head->next;
                if(_head != nullptr) {
                    _head->prev = nullptr;
                }
                else {
                    _tail = nullptr;
                }
                delete temp;
                --_size;
            }

            void pop_back() {
                if(_tail == nullptr) { throw std::out_of_range("out of bounds"); }
                dNode<T>* temp = _tail;
                _tail = _tail->prev;
                if(_tail != nullptr) {
                    _tail->next = nullptr;
                }
                else {
                    _head = nullptr;
                }
                delete temp;
                --_size;
            }

            std::size_t size() const { return _size; }
            dNode<T>* head() const { return _head; }
            dNode<T>* tail() const { return _tail; }

            std::optional<std::size_t> find(const T& data) const {
                dNode<T>* curr = _head;
                std::size_t index = 0;
                while(curr != nullptr) {
                    if(curr->data == data) { return index; }
                    curr = curr->next;
                    ++index;
                }
                return std::nullopt;
            }

            void erase(std::size_t index) {
                if(index >= _size) { throw std::out_of_range("out of bounds"); }
                if(index == 0) {
                    pop_front();
                    return;
                }
                if(index == _size - 1) {
                    pop_back();
                    return;
                }
                dNode<T>* curr = _head;
                for(std::size_t i = 0; i < index; ++i) {
                    curr = curr->next;
                }
                curr->prev->next = curr->next;
                curr->next->prev = curr->prev;
                delete curr;
                --_size;
            }

            T& operator[](std::size_t index) {
                if(index >= _size) { throw std::out_of_range("out of bounds"); }
                dNode<T>* curr;
                if(index < _size / 2) {
                    curr = _head;
                    for(std::size_t i = 0; i < index; ++i) {
                        curr = curr->next;
                    }
                }
                else {
                    curr = _tail;
                    for(std::size_t i = 0; i < _size - index - 1; ++i) {
                        curr = curr->prev;
                    }
                }
                return curr->data;
            }

            T operator[](std::size_t index) const {
                if(index >= _size) { throw std::out_of_range("out of bounds"); }
                dNode<T>* curr;
                if(index < _size / 2) {
                    curr = _head;
                    for(std::size_t i = 0; i < index; ++i) {
                        curr = curr->next;
                    }
                }
                else {
                    curr = _tail;
                    for(std::size_t i = 0; i < _size - index - 1; ++i) {
                        curr = curr->prev;
                    }
                }
                return curr->data;
            }
    };
}
