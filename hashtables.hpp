#pragma once

#include<cstddef>
#include<random>
#include<functional>

namespace hashtables {
    template<typename Key, typename Value>
    class StaticTable {
        constexpr static std::size_t _capacity = 1000000;
        constexpr static std::size_t PRIME = 1000003;
        std::size_t _size;
        std::random_device _rd;
        std::mt19937 _gen;
        std::size_t a, b;

        Key *_keys;
        Value *_values;

        std::size_t hash(const Key& key) const {
            std::hash<Key> h;
            return ((a * h(key) + b) % PRIME) % _capacity;
        }

        public:
            StaticTable() : _size(0), _gen(_rd()), _keys(new Key[_capacity]), _values(new Value[_capacity]) {}

            ~StaticTable() {
                delete[] _keys;
                delete[] _values;
            }

            StaticTable(const StaticTable&) = delete;
            StaticTable& operator=(const StaticTable&) = delete;
            
            StaticTable(StaticTable&& other) noexcept : _size(other._size), _gen(std::move(other._gen)), _keys(other._keys), _values(other._values) {
                other._keys = nullptr;
                other._values = nullptr;
                other._size = 0;
            }

            StaticTable& operator=(StaticTable&& other) noexcept {
                if (this != &other) {
                    delete[] _keys;
                    delete[] _values;
                    _size = other._size;
                    _gen = std::move(other._gen);
                    _keys = other._keys;
                    _values = other._values;
                    other._keys = nullptr;
                    other._values = nullptr;
                    other._size = 0;
                }
                return *this;
            }

            std::size_t size() const { return _size; }
            std::size_t capacity() const { return _capacity; }

            void insert(Key key, Value value) {
                
            }
    };
}