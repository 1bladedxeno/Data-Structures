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
        bool tombstone;

        Data(Key _key, Value _val) : key(_key), val(_val), exists(true), tombstone(false) {}
        Data(bool _tombstone = false) : key(Key()), val(Value()), exists(_tombstone), tombstone(_tombstone) {}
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
            StaticTable(std::size_t capacity = 16) : _capacity((capacity == 0 ? 16 : capacity)), _size(0), _gen(_rd()), a(std::uniform_int_distribution<std::size_t>(1, PRIME - 1)(_gen)), b(std::uniform_int_distribution<std::size_t>(0, PRIME - 1)(_gen)), _data(_capacity) {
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

        array::DynamicArray<Data<Key, Value>> _data;

        std::size_t hash(const Key& key) const {
            std::hash<Key> hasher;
            return hasher(key) % _capacity;
        }

        void resize(std::size_t newCapacity) {
            if(newCapacity <= _capacity) { return; }

            array::DynamicArray<Data<Key, Value>> oldData = std::move(_data);
            std::size_t oldCapacity = _capacity;

            _capacity = newCapacity;
            _size = 0;
            _data = array::DynamicArray<Data<Key, Value>>(_capacity);
            for(std::size_t i = 0; i < _capacity; ++i) { _data.push_back(Data<Key, Value>()); }

            for(std::size_t i = 0; i < oldCapacity; ++i) {
                if(oldData[i].exists) {
                    insert(oldData[i].key, oldData[i].val);
                }
            }
        }

        public:
            LinearProbing(std::size_t capacity = 16) : _capacity((capacity == 0 ? 16 : capacity)), _size(0), _data(_capacity) {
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
                std::size_t initial = idx;
                std::size_t firstTombstone = _capacity;

                while(_data[idx].exists || _data[idx].tombstone) {
                    if(_data[idx].exists && _data[idx].key == key) {
                        _data[idx].val = val;
                        return;
                    }
                    if(_data[idx].tombstone && firstTombstone == _capacity) {
                        firstTombstone = idx;
                    }
                    idx = (idx + 1) % _capacity;
                    if(idx == initial) { break; }
                }

                std::size_t target = (firstTombstone != _capacity) ? firstTombstone : idx;
                _data[target] = Data<Key, Value>(key, val);
                ++_size;
            }

            Value get(const Key& key) const {
                std::size_t idx = hash(key);
                std::size_t initial = idx;

                while(_data[idx].exists || _data[idx].tombstone) {
                    if(_data[idx].exists && _data[idx].key == key) { return _data[idx].val; }
                    idx = (idx + 1) % _capacity;
                    if(idx == initial) { break; }
                }

                throw std::out_of_range("key not found");
            }

            void erase(const Key& key) {
                if(_size == 0) { return; }

                std::size_t idx = hash(key);
                std::size_t initial = idx;

                while(_data[idx].exists || _data[idx].tombstone) {
                    if(_data[idx].exists && _data[idx].key == key) {
                        _data[idx] = Data<Key, Value>();
                        _data[idx].tombstone = true;
                        --_size;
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
                std::size_t firstTombstone = _capacity;

                while(_data[idx].exists || _data[idx].tombstone) {
                    if(_data[idx].exists && _data[idx].key == key) { return _data[idx].val; }
                    if(_data[idx].tombstone && firstTombstone == _capacity) {
                        firstTombstone = idx;
                    }
                    idx = (idx + 1) % _capacity;
                    if(idx == initial) { break; }
                }

                std::size_t target = (firstTombstone != _capacity) ? firstTombstone : idx;
                _data[target] = Data<Key, Value>(key, Value());
                ++_size;
                
                return _data[target].val;
            }

            const Value& operator[](const Key& key) const {
                std::size_t idx = hash(key);
                std::size_t initial = idx;

                while(_data[idx].exists || _data[idx].tombstone) {
                    if(_data[idx].exists && _data[idx].key == key) { return _data[idx].val; }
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
            SeparateChaining(std::size_t capacity = 16) : _capacity((capacity == 0 ? 16 : capacity)), _size(0), _gen(_rd()), a(std::uniform_int_distribution<std::size_t>(1, PRIME - 1)(_gen)), b(std::uniform_int_distribution<std::size_t>(0, PRIME - 1)(_gen)), _data(_capacity) {
                for(std::size_t i = 0; i < _capacity; ++i) { _data.push_back(linkedlist::doubly<Data<Key, Value>>()); }
            }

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

                for(std::size_t i = 0; i < _data[idx].size(); ++i) {
                    if(_data[idx][i].key == key) {
                        _data[idx][i].val = val;
                        return;
                    }
                }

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

            const Value& operator[](const Key& key) const {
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
