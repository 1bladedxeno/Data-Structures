#pragma once

#include<cstddef>
#include<random>
#include<functional>
#include"array.hpp"
#include"linkedlist.hpp"

namespace hashtables {
    template<typename Key, typename Value>
    struct Data {
        Key key;
        Value val;
        bool exists;

        Data(Key _key, Value _val) : key(_key), val(_val), exists(true) {}
        Data() : key(Key()), val(Value()), exists(false) {}
    };

    template<typename Key, typename Value>
    class StaticTable {
        std::size_t _capacity;
        std::size_t _size;
        constexpr static std::size_t PRIME = 4294967291ULL;
        std::random_device _rd;
        std::mt19937 _gen;
        const std::size_t a;
        const std::size_t b;

        array::StaticArray<Data<Key, Value>> _data;

        std::size_t hash(const Key& key) const {
            std::hash<Key> hasher;
            return (a * hasher(key) + b) % PRIME % _capacity;
        }

        public:
            StaticTable(std::size_t capacity = 100000) : _capacity((capacity == 0 ? 100000 : capacity)), _size(0), _gen(_rd()), a(std::uniform_int_distribution<std::size_t>(1, PRIME - 1)(_gen)), b(std::uniform_int_distribution<std::size_t>(0, PRIME - 1)(_gen)), _data(_capacity) {
                for(std::size_t i = 0; i < _capacity; ++i) { _data.push_back(Data<Key, Value>()); }
            }

            StaticTable(const StaticTable& other) : _capacity(other._capacity), _size(other._size), _gen(_rd()), a(std::uniform_int_distribution<std::size_t>(1, PRIME - 1)(_gen)), b(std::uniform_int_distribution<std::size_t>(0, PRIME - 1)(_gen)), _data(other._data) {}

            StaticTable& operator=(const StaticTable& other) {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = other._data;
                }

                return *this;
            }

            StaticTable(StaticTable&& other) noexcept : _capacity(other._capacity), _size(other._size), _gen(_rd()), a(std::uniform_int_distribution<std::size_t>(1, PRIME - 1)(_gen)), b(std::uniform_int_distribution<std::size_t>(0, PRIME - 1)(_gen)), _data(std::move(other._data)) {
                other._capacity = 0;
                other._size = 0;
            }

            StaticTable& operator=(StaticTable&& other) noexcept {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = std::move(other._data);

                    other._capacity = 0;
                    other._size = 0;
                }

                return *this;
            }

            void insert(const Key& key, const Value& val) {
                std::size_t idx = hash(key);

                if(_data[idx].exists) {
                    if(_data[idx].key == key) {
                        _data[idx].val = val;
                        return;
                    }
                }

                _data[idx] = Data<Key, Value>(key, val);

                ++_size;
            }

            Value get(const Key& key) const {
                std::size_t idx = hash(key);

                if(_data[idx].exists && _data[idx].key == key) { return _data[idx].val; }

                throw std::out_of_range("key not found");
            }

            void erase(const Key& key) {
                if(_size == 0) { return; }

                std::size_t idx = hash(key);

                if(_data[idx].exists && _data[idx].key == key) {
                    _data[idx] = Data<Key, Value>();
                    --_size;
                }
            }

            Value& operator[](const Key& key) {
                std::size_t idx = hash(key);

                if(!_data[idx].exists || _data[idx].key != key) {
                    _data[idx] = Data<Key, Value>(key, Value());
                    ++_size;
                }
                
                return _data[idx].val;
            }

            const Value& operator[](const Key& key) const {
                std::size_t idx = hash(key);

                if(!_data[idx].exists || _data[idx].key != key) { throw std::out_of_range("key not found"); }
                
                return _data[idx].val;
            }

            std::size_t size() const { return _size; }
            std::size_t capacity() const { return _capacity; }
    };

    template<typename Key, typename Value>
    class LinearProbing {
        std::size_t _capacity;
        std::size_t _size;

        Key _tombstone;

        array::DynamicArray<Data<Key, Value>> _data;

        std::size_t hash(const Key& key) const {
            std::hash<Key> hasher;
            return hasher(key) % _capacity;
        }

        void resize(std::size_t newCapacity) {
            if(newCapacity <= _capacity) { return; }

            _capacity = newCapacity;

            _data.resize(_capacity);
        }

        public:
            LinearProbing(std::size_t capacity = 100000) : _capacity((capacity == 0 ? 100000 : capacity)), _size(0), _data(_capacity) {
                for(std::size_t i = 0; i < _capacity; ++i) { _data.push_back(Data<Key, Value>()); }
            }

            LinearProbing(const LinearProbing& other) : _capacity(other._capacity), _size(other._size), _data(other._data) {}

            LinearProbing& operator=(const LinearProbing& other) {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = other._data;
                }

                return *this;
            }

            LinearProbing(LinearProbing&& other) noexcept : _capacity(other._capacity), _size(other._size), _data(std::move(other._data)) {
                other._capacity = 0;
                other._size = 0;
            }

            LinearProbing& operator=(LinearProbing&& other) noexcept {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = std::move(other._data);

                    other._capacity = 0;
                    other._size = 0;
                }

                return *this;
            }

            void insert(const Key& key, const Value& val) {
                if(_size >= _capacity) { resize(_capacity*2); }

                std::size_t idx = hash(key);

                while(_data[idx].exists || _data[idx].key == _tombstone) {
                    if(_data[idx].key == key) {
                        _data[idx].val = val;
                        return;
                    }
                    idx = (idx + 1) % _capacity;
                }

                _data[idx] = Data<Key, Value>(key, val);
                ++_size;
            }

            Value get(const Key& key) const {
                std::size_t idx = hash(key);
                std::size_t initial = idx;

                while(_data[idx].exists) {
                    if(_data[idx].key == key) { return _data[idx].val; }
                    idx = (idx + 1) % _capacity;
                    if(idx == initial) { break; }
                }

                throw std::out_of_range("key not found");
            }

            void erase(const Key& key) {
                if(_size == 0) { return; }

                std::size_t idx = hash(key);
                std::size_t initial = idx;

                while(_data[idx].exists) {
                    if(_data[idx].key == key) {
                        _data[idx].key = _tombstone;
                        return;
                    }
                    idx = (idx + 1) % _capacity;
                    if(idx == initial) { break; }
                }
            }

            Value& operator[](const Key& key) {
                if(_size >= _capacity) { resize(_capacity*2); }

                std::size_t idx = hash(key);
                std::size_t initial = idx;

                while(_data[idx].exists) {
                    if(_data[idx].key == key) { return _data[idx].val; }
                    idx = (idx + 1) % _capacity;
                    if(idx == initial) { break; }
                }

                _data[idx] = Data<Key, Value>(key, Value());
                ++_size;
                
                return _data[idx].val;
            }

            const Value& operator[](const Key& key) const {
                std::size_t idx = hash(key);
                std::size_t initial = idx;

                while(_data[idx].exists) {
                    if(_data[idx].key == key) { return _data[idx].val; }
                    idx = (idx + 1) % _capacity;
                    if(idx == initial) { break; }
                }

                throw std::out_of_range("key not found");
            }

            std::size_t size() const { return _size; }
            std::size_t capacity() const { return _capacity; }
    };

    template<typename Key, typename Value>
    class SeparateChaining {
        std::size_t _capacity;
        std::size_t _size;
        constexpr static std::size_t PRIME = 4294967291ULL;
        std::random_device _rd;
        std::mt19937 _gen;
        const std::size_t a;
        const std::size_t b;

        array::StaticArray<linkedlist::doubly<Data<Key, Value>>> _data;

        std::size_t hash(const Key& key) const {
            std::hash<Key> hasher;
            return (a * hasher(key) + b) % PRIME % _capacity;
        }

        public:
            SeparateChaining(std::size_t capacity = 100000) : _capacity((capacity == 0 ? 100000 : capacity)), _size(0), _gen(_rd()), a(std::uniform_int_distribution<std::size_t>(1, PRIME - 1)(_gen)), b(std::uniform_int_distribution<std::size_t>(0, PRIME - 1)(_gen)), _data(_capacity) {}

            SeparateChaining(const SeparateChaining& other) : _capacity(other._capacity), _size(other._size), _gen(_rd()), a(std::uniform_int_distribution<std::size_t>(1, PRIME - 1)(_gen)), b(std::uniform_int_distribution<std::size_t>(0, PRIME - 1)(_gen)), _data(other._data) {}

            SeparateChaining& operator=(const SeparateChaining& other) {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = other._data;
                }

                return *this;
            }

            SeparateChaining(SeparateChaining&& other) noexcept : _capacity(other._capacity), _size(other._size), _gen(_rd()), a(std::uniform_int_distribution<std::size_t>(1, PRIME - 1)(_gen)), b(std::uniform_int_distribution<std::size_t>(0, PRIME - 1)(_gen)), _data(std::move(other._data)) {
                other._capacity = 0;
                other._size = 0;
            }

            SeparateChaining& operator=(SeparateChaining&& other) noexcept {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = std::move(other._data);

                    other._capacity = 0;
                    other._size = 0;
                }

                return *this;
            }

            void insert(const Key& key, const Value& val) {
                std::size_t idx = hash(key);

                _data[idx].push_back(Data<Key, Value>(key, val));
                ++_size;
            }

            Value get(const Key& key) const {
                std::size_t idx = hash(key);

                for(std::size_t i = 0; i < _data[idx].size(); ++i) {
                    if(_data[idx][i].key == key) { return _data[idx][i].val; }
                }

                throw std::out_of_range("key not found");
            }

            void erase(const Key& key) {
                std::size_t idx = hash(key);

                for(std::size_t i = 0; i < _data[idx].size(); ++i) {
                    if(_data[idx][i].key == key) {
                        _data[idx].erase(i);
                        --_size;
                        return;
                    }
                }
            }

            Value& operator[](const Key& key) {
                std::size_t idx = hash(key);

                for(std::size_t i = 0; i < _data[idx].size(); ++i) {
                    if(_data[idx][i].key == key) { return _data[idx][i].val; }
                }

                _data[idx].push_back(Data<Key, Value>(key, Value()));
                ++_size;
                
                return _data[idx][_data[idx].size() - 1].val;
            }

            Value& operator[](const Key& key) const {
                std::size_t idx = hash(key);

                for(std::size_t i = 0; i < _data[idx].size(); ++i) {
                    if(_data[idx][i].key == key) { return _data[idx][i].val; }
                }

                throw std::out_of_range("key not found");
            }

            std::size_t size() const { return _size; }
            std::size_t capacity() const { return _capacity; }
    };
}
