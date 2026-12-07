#pragma once 
#include "small_vector.h"
#include <cstddef>
#include <cstring>
#include <ranges>

namespace nostd {
    template<size_t N>
    class small_string {
        nostd::small_vector<char, N+1> data_;

        public:
        small_string() {
            data_.push_back('\0');
        }

        small_string(const char* s) {
            size_t size = strlen(s);
            for(size_t i = 0;i<size;i++) {
                push_back(s[i]);
            }
        }

        small_string(const char* s, size_t size) {
            for(size_t i = 0;i<size;i++) {
                push_back(s[i]);
            }
        }

        small_string(const char* s, size_t start, size_t end) {
            for(size_t i = start;i<end;i++) {
                push_back(s[i]);
            }
        }

        small_string(const small_string& s) {
            size_t size = s.size();
            for(size_t i = 0;i<size;i++) {
                push_back(s[i]);
            }
        }

        small_string(small_string& s) {
            size_t size = s.size();
            for(size_t i = 0;i<size;i++) {
                push_back(s[i]);
            }
        }


        void push_back(char c) {
            data_.pop_back();
            data_.push_back(c);
            data_.push_back('\0');
        }


        size_t size() const noexcept {
            return data_.size() - 1;
        }

        size_t capacity() const {
            return data_.capacity() - 1;
        }

        char* begin() noexcept { return data_.data(); }
        char* end() noexcept { return data_.data()+ size(); }

        const char* begin() const noexcept { return data_.data(); }
        const char* end() const noexcept { return data_.data() + size(); }

        const char* cbegin() const noexcept { return begin(); }
        const char* cend() const noexcept { return end(); }

        char& operator[](std::size_t i) noexcept { return data_[i]; }
        const char& operator[](std::size_t i) const noexcept { return data_[i]; }

        char* data() noexcept {
            return data_.data();
        }

        const char* data() const noexcept {
            return data_.data();
}

        const small_string substr(size_t pos) {
            return small_string(data_.data(), pos, size());
        }

        const small_string substr(size_t start, size_t end) {
            return small_string(data_.data(), start, end);
        }

        void append(const small_string& s) {
            if (this == &s) {
                small_string tmp(s);
                append(tmp.data(), tmp.size());
                return;
            }

            append(s.data(), s.size());
        }

        void append(const char* s, size_t len) {
            for(size_t i = 0; i < len; i++) {
                push_back(s[i]);
            }
        }

        bool empty() const noexcept {
            return size() == 0;
        }

        char* c_str() noexcept {
            return data_.data();
        }

        const char* c_str() const noexcept {
            return data_.data();
        }

        void clear() {
            data_.clear();
            data_.push_back('\0');
        }

        void pop_back() {
            if (empty())
                return;

            data_.pop_back();
            data_[size()] = '\0';
        }

        bool compare(const small_string& s) {
            return strcmp(c_str(), s.c_str()) == 0;
        }

        small_string operator+(const small_string s) const {
            small_string res(*this);
            res.append(s);
            return res;
        }

        small_string& operator+=(const small_string s) const {
            append(s);
            return *this;
        }

        bool operator==(const small_string& s) {
            return compare(*this, s);
        }

        bool operator!=(const small_string& s) {
            return !compare(*this, s);
        }

    };
}

