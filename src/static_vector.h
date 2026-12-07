#pragma once 


#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>

#include <new>

class OutOfMemory : public std::bad_alloc {
    std::string err;
public:
    OutOfMemory(const std::string& s) : err(s) {}
    const char* what() const noexcept override {
        return err.c_str();
    }
};

namespace nostd {
    template<typename T, size_t N>
    class static_vector {
        T* data_;
        size_t size_;
        size_t capacity_;
        alignas(T) std::byte inline_[N * sizeof(T)];

        T* inline_buf() noexcept {
            return std::launder(reinterpret_cast<T*>(inline_));
        }


        
        public:
        static_vector() noexcept : data_(inline_buf()), size_(0), capacity_(N) {}


        static_vector(static_vector& v) {
            for(auto &x : v) {
                push_back(x);
            }
        }

        static_vector(T* v, size_t s) {
            for(size_t i = 0;i<s;i++) {
                push_back(v[i]);
            }
        }

        static_vector(std::initializer_list<T> l) {
            for(auto& x : l) {
                push_back(x);
            }
        }



        void push_back(const T& v) {
            emplace_back(v);
        }

        void push_back(T&& v) {
            emplace_back(std::move(v));
        }

        void pop_back() {
            if(size_>0) {
                size_--;
                std::destroy_at(data_ + size_);
            }
        }

        T& at(std::size_t i) {
            if (i >= size_) throw std::out_of_range("static_vector::at");
            return data_[i];
        }
        const T& at(std::size_t i) const {
            if (i >= size_) throw std::out_of_range("static_vector::at");
            return data_[i];
        }

        T* erase(const T* pos) {
            size_t index = pos - begin();

            for (size_t i = index; i + 1 < size_; ++i) {
                data_[i] = std::move(data_[i + 1]);
            }

            data_[--size_].~T();

            return begin() + index;
        }

        T* erase(const T* first, const T* last) {
            size_t start = first - begin();
            size_t finish = last - begin();
            size_t count = finish - start;

            if (count == 0)
                return begin() + start;

            for (size_t i = start; i + count < size_; ++i) {
                data_[i] = std::move(data_[i + count]);
            }

            for (size_t i = 0; i < count; ++i)
                data_[--size_].~T();

            return begin() + start;
        }

        T& front() { return at(0); }
        const T& front() const { return at(0); }
        T& back() { return at(size_ - 1); }
        const T& back() const { return at(size_ - 1); }

        void shrink_to_fit() noexcept {}

        void resize(size_t new_size) {
            if(new_size < size_) {
                std::destroy(data_ + new_size, data_ + size_);
                size_ = new_size;
            }
            else if(new_size > size_) {
                if(new_size>capacity_) throw OutOfMemory("Out of static memory");
                std::uninitialized_value_construct(data_ + size_, data_ + new_size);
                size_ = new_size;
            }
        }

        template <class... A>
        T& emplace_back(A&&... a) {
            if (size_ >= capacity_) {
                throw OutOfMemory("Out of static memory");
            }
            T* slot = ::new (static_cast<void*>(data_ + size_)) T(std::forward<A>(a)...);
            ++size_;
            return *slot;
        }

        void clear() noexcept {
            std::destroy(data_, data_ + size_);
            size_ = 0;
        }

        T* data() {
            return data_;
        }
        const T* data() const noexcept { return data_; }

        bool empty() const {
            return size_ == 0;
        }

        void reserve(std::size_t n) {
            if (n > N) {
                throw OutOfMemory("Out of static memory");
            }
        }

        size_t size() const {
            return size_;
        }

        size_t capacity() const {
            return capacity_;
        }

        T* begin() noexcept { return data_; }
        T* end() noexcept { return data_ + size_; }

        const T* begin() const noexcept { return data_; }
        const T* end() const noexcept { return data_ + size_; }

        const T* cbegin() const noexcept { return begin(); }
        const T* cend() const noexcept { return end(); }

        T& operator[](std::size_t i) noexcept { return data_[i]; }
        const T& operator[](std::size_t i) const noexcept { return data_[i]; }



        static_vector(const static_vector&) = delete;
        static_vector& operator=(const static_vector&) = delete;


        ~static_vector() {
            std::destroy(data_, data_ + size_);
        }
    };
}

