#pragma once

#include<cstddef>
#include<random>
#include<functional>
#include"array.hpp"

//unfinished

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
        constexpr static std::size_t _capacity = 1000000;
        constexpr static std::size_t PRIME = 1000003;
        std::random_device _rd;
        std::mt19937 _gen;
        std::size_t a, b;
        std::size_t _size;

        array::StaticArray<Data<Key, Value>> _data;

        std::size_t hash(const Key& key) const {
            std::hash<Key> h;
            return ((a * h(key) + b) % PRIME) % _capacity;
        }

        public:
            StaticTable(Key default_Key = Key(), Value default_Value = Value()) : _gen(_rd()), _data(_capacity) {
                for(std::size_t i = 0; i < _capacity; ++i) {

                }
                std::uniform_int_distribution<> dist(0, 10000);

                a = dist(gen());
                b = dist(gen());
            }

            ~StaticTable() = default;

            StaticTable(const StaticTable&) = delete;
            StaticTable& operator=(const StaticTable&) = delete;
            
            StaticTable(StaticTable&& other) noexcept : _size(other._size), _gen(std::move(other._gen)), _data(std::move(other._data)) {}

            StaticTable& operator=(StaticTable&& other) noexcept {
                if (this != &other) {
                    _data = std::move(other._data);
                    _gen = std::move(other._gen);
                    a = other.a;
                    b = other.b;
                }
                return *this;
            }

            std::size_t size() const { return _size; }
            std::size_t capacity() const { return _capacity; }

            void insert(Key key, Value value) {
                std::size_t idx = hash(key);

                if(_data[idx].exists) {
                    _data[idx].val;
                    return;
                }

                _data[idx].key = key;
                _data[idx].val = value;
                _data[idx].exists = true;
            }
    };
}
