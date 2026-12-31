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
        /// Constructs an empty small_string.
        small_string() {
            data_.push_back('\0');
        }

        /// Constructs a small_string from a null-terminated C-string.
        small_string(const char* s) : small_string() {
            size_t size = strlen(s);
            for(size_t i = 0;i<size;i++) {
                push_back(s[i]);
            }
        }

        /// Constructs a small_string from a character buffer and its length.
        small_string(const char* s, size_t size) : small_string() {
            for(size_t i = 0;i<size;i++) {
                push_back(s[i]);
            }
        }

        /// Constructs a small_string from a slice [start, end) of a character buffer.
        small_string(const char* s, size_t start, size_t end) : small_string() {
            for(size_t i = start;i<end;i++) {
                push_back(s[i]);
            }
        }

        /// Copy constructor.
        small_string(const small_string& s) : small_string() {
            size_t size = s.size();
            for(size_t i = 0;i<size;i++) {
                push_back(s[i]);
            }
        }

        /// Non-const copy constructor.
        small_string(small_string& s) : small_string() {
            size_t size = s.size();
            for(size_t i = 0;i<size;i++) {
                push_back(s[i]);
            }
        }

        /// Appends a single character to the end of the string.
        void push_back(char c) {
            data_.pop_back();
            data_.push_back(c);
            data_.push_back('\0');
        }

        /// Returns the number of characters in the string (excluding the null terminator).
        size_t size() const noexcept {
            return data_.size() - 1;
        }

        /// Returns the number of characters that can be held without reallocating.
        size_t capacity() const {
            return data_.capacity() - 1;
        }

        /// Returns an iterator to the beginning.
        char* begin() noexcept { return data_.data(); }
        /// Returns an iterator to the end.
        char* end() noexcept { return data_.data()+ size(); }

        /// Returns a const iterator to the beginning.
        const char* begin() const noexcept { return data_.data(); }
        /// Returns a const iterator to the end.
        const char* end() const noexcept { return data_.data() + size(); }

        /// Returns a const iterator to the beginning.
        const char* cbegin() const noexcept { return begin(); }
        /// Returns a const iterator to the end.
        const char* cend() const noexcept { return end(); }

        /// Returns a reference to the character at index i without bounds checking.
        char& operator[](std::size_t i) noexcept { return data_[i]; }
        /// Returns a const reference to the character at index i without bounds checking.
        const char& operator[](std::size_t i) const noexcept { return data_[i]; }

        /// Returns a pointer to the underlying null-terminated character array.
        char* data() noexcept {
            return data_.data();
        }

        /// Returns a const pointer to the underlying null-terminated character array.
        const char* data() const noexcept {
            return data_.data();
        }

        /// Returns a substring starting at pos to the end of the string.
        const small_string substr(size_t pos) {
            return small_string(data_.data(), pos, size());
        }

        /// Returns a substring in the range [start, end).
        const small_string substr(size_t start, size_t end) {
            return small_string(data_.data(), start, end);
        }

        /// Appends another small_string to the end of this string.
        void append(const small_string& s) {
            if (this == &s) {
                small_string tmp(s);
                append(tmp.data(), tmp.size());
                return;
            }

            append(s.data(), s.size());
        }

        /// Appends len characters from the buffer s to the end of this string.
        void append(const char* s, size_t len) {
            for(size_t i = 0; i < len; i++) {
                push_back(s[i]);
            }
        }

        /// Returns true if the string is empty.
        bool empty() const noexcept {
            return size() == 0;
        }

        /// Returns a pointer to the null-terminated C-string.
        char* c_str() noexcept {
            return data_.data();
        }

        /// Returns a const pointer to the null-terminated C-string.
        const char* c_str() const noexcept {
            return data_.data();
        }

        /// Clears the string, leaving it empty.
        void clear() {
            data_.clear();
            data_.push_back('\0');
        }

        /// Removes the last character if the string is non-empty.
        void pop_back() {
            if (empty())
                return;

            data_.pop_back();
            data_[size()] = '\0';
        }

        /// Returns true if this string is equal to s.
        bool compare(const small_string& s) const {
            return strcmp(c_str(), s.c_str()) == 0;
        }

        /// Concatenates this string and s, returning a new small_string.
        small_string operator+(const small_string& s) const {
            small_string res(*this);
            res.append(s);
            return res;
        }

        /// Appends s to this string and returns *this.
        small_string& operator+=(const small_string& s) {
            append(s);
            return *this;
        }

        /// Returns true if this string is equal to s.
        bool operator==(const small_string& s) const {
            return compare(s);
        }

        /// Returns true if this string is not equal to s.
        bool operator!=(const small_string& s) const {
            return !compare(s);
        }

    };
}

