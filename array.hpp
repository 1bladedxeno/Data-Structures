#pragma once

#include<cstddef>
#include<stdexcept>

namespace array {
    template<typename v>
    class DynamicArray {
        std::size_t _capacity;
        std::size_t _size;
        v *_data;

        public:
            DynamicArray(std::size_t capacity = 10) : _capacity((capacity == 0 ? 10 : capacity)), _size(0), _data(new v[_capacity]) {}

            DynamicArray(const DynamicArray& other) : _capacity(other._capacity), _size(other._size), _data(new v[_capacity]) {
                for(std::size_t i = 0; i < _size; ++i) { _data[i] = other._data[i]; }
            }

            DynamicArray& operator=(const DynamicArray& other) {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = new v[_capacity];

                    for(std::size_t i = 0; i < _size; ++i) { _data[i] = other._data[i]; }
                }

                return *this;
            }

            DynamicArray(DynamicArray&& other) : _capacity(other._capacity), _size(other._size), _data(other._data) {
                other._capacity = 0;
                other._size = 0;
                other._data = nullptr;
            }

            DynamicArray& operator=(DynamicArray&& other) {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = other._data;

                    other._capacity = 0;
                    other._size = 0;
                    other._data = nullptr;
                }

                return *this;
            }

            ~DynamicArray() {
                delete[] _data;
            }

            void resize(std::size_t newCapacity) {
                _capacity = newCapacity;

                if(_size > _capacity) { _size = _capacity; }

                v *temp = new v[_capacity];
                for(std::size_t i = 0; i < _size; ++i) { temp[i] = _data[i]; }

                delete[] _data;
                _data = temp;
            }

            void push_back(const v& value) {
                if(_size + 1 >= _capacity) { resize(_capacity*2); }

                _data[_size++] = value;
            }

            v pop_back() {
                if(_size == 0) { throw std::out_of_range("empty array"); }

                if(_size < _capacity/4) { resize(_capacity/2); }

                return _data[--_size];
            }

            int find(const v& value) {
                if(_size == 0) { throw std::out_of_range("empty array"); }

                for(std::size_t i = 0; i < _size; ++i) {
                    if(_data[i] == value) { return static_cast<int>(i); }
                }

                return -1;
            }

            void erase(const v& value) {
                if(_size == 0) { return; }

                int idx = find(value);

                if(idx == -1) { return; }

                v *temp = new v[_capacity];
                for(std::size_t i = 0; i < idx; ++i) { temp[i] = _data[i]; }
                for(std::size_t i = idx; i < _size-1; ++i) { temp[i] = _data[i + 1]; }

                delete[] _data;
                _data = temp;
                _size--;
            }

            std::size_t size() { return _size; }
            std::size_t capacity() { return _capacity; }

            v& operator[](std::size_t idx) {
                if(idx >= _size) { throw std::out_of_range("out of bounds"); }

                return _data[idx];
            }

            const v& operator[](std::size_t idx) {
                if(idx >= _size) { throw std::out_of_range("out of bounds"); }

                return _data[idx];
            }
    };

    template<typename v>
    class StaticArray {
        std::size_t _capacity;
        std::size_t _size;
        v *_data;

        public:
            StaticArray(std::size_t capacity = 10) : _capacity((capacity == 0 ? 10 : capacity)), _size(0), _data(new v[_capacity]) {}

            StaticArray(const StaticArray& other) : _capacity(other._capacity), _size(other._size), _data(new v[_capacity]) {
                for(std::size_t i = 0; i < _size; ++i) { _data[i] = other._data[i]; }
            }

            StaticArray& operator=(const StaticArray& other) {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = new v[_capacity];

                    for(std::size_t i = 0; i < _size; ++i) { _data[i] = other._data[i]; }
                }

                return *this;
            }

            StaticArray(StaticArray&& other) : _capacity(other._capacity), _size(other._size), _data(other._data) {
                other._capacity = 0;
                other._size = 0;
                other._data = nullptr;
            }

            StaticArray& operator=(StaticArray&& other) {
                if(this != &other) {
                    _capacity = other._capacity;
                    _size = other._size;
                    _data = other._data;

                    other._capacity = 0;
                    other._size = 0;
                    other._data = nullptr;
                }

                return *this;
            }

            ~StaticArray() {
                delete[] _data;
            }

            void push_back(const v& value) {
                if(_size + 1 >= _capacity) { throw std::out_of_range("out of bounds"); }

                _data[_size++] = value;
            }

            v pop_back() {
                if(_size == 0) { throw std::out_of_range("empty array"); }

                return _data[--_size];
            }

            int find(const v& value) const {
                for(std::size_t i = 0; i < _size; ++i) {
                    if(_data[i] == value) { return static_cast<int>(i); }
                }

                return -1;
            }

            void erase(const v& value) {
                int idx = find(value);

                if(idx == -1) { return; }

                v *temp = new v[_capacity];
                for(std::size_t i = 0; i < idx; ++i) { temp[i] = _data[i]; }
                for(std::size_t i = idx; i < _size-1; ++i) { temp[i] = _data[i + 1]; }

                delete[] _data;
                _data = temp;
                _size--;
            }

            std::size_t size() const { return _size; }
            const std::size_t capacity() const { return _capacity; }

            v& operator[](std::size_t idx) {
                if(idx >= _size) { throw std::out_of_range("out of bounds"); }

                return _data[idx];
            }

            const v& operator[](std::size_t idx) {
                if(idx >= _size) { throw std::out_of_range("out of bounds"); }

                return _data[idx];
            }
    };
}