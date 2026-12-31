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
        /// Constructs an empty static_vector.
        static_vector() noexcept : data_(inline_buf()), size_(0), capacity_(N) {}

        /// Constructs a static_vector by copying elements from another static_vector.
        static_vector(static_vector& v) : static_vector() {
            for(auto &x : v) {
                push_back(x);
            }
        }

        /// Constructs a static_vector from a raw array pointer and element count.
        static_vector(T* v, size_t s) : static_vector() {
            for(size_t i = 0;i<s;i++) {
                push_back(v[i]);
            }
        }

        /// Constructs a static_vector from an initializer list.
        static_vector(std::initializer_list<T> l) : static_vector() {
            for(auto& x : l) {
                push_back(x);
            }
        }

        /// Appends a copy of v to the end of the vector.
        void push_back(const T& v) {
            emplace_back(v);
        }

        /// Appends v to the end of the vector by moving it.
        void push_back(T&& v) {
            emplace_back(std::move(v));
        }

        /// Removes the last element if the vector is non-empty.
        void pop_back() {
            if(size_>0) {
                size_--;
                std::destroy_at(data_ + size_);
            }
        }

        /// Returns a reference to the element at index i with bounds checking.
        T& at(std::size_t i) {
            if (i >= size_) throw std::out_of_range("static_vector::at");
            return data_[i];
        }
        /// Returns a const reference to the element at index i with bounds checking.
        const T& at(std::size_t i) const {
            if (i >= size_) throw std::out_of_range("static_vector::at");
            return data_[i];
        }

        /// Removes the element at pos and returns an iterator to the following element.
        T* erase(const T* pos) {
            size_t index = pos - begin();

            for (size_t i = index; i + 1 < size_; ++i) {
                data_[i] = std::move(data_[i + 1]);
            }

            data_[--size_].~T();

            return begin() + index;
        }

        /// Removes elements in the range [first, last) and returns an iterator to the following element.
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

        /// Returns a reference to the first element.
        T& front() { return at(0); }
        /// Returns a const reference to the first element.
        const T& front() const { return at(0); }
        /// Returns a reference to the last element.
        T& back() { return at(size_ - 1); }
        /// Returns a const reference to the last element.
        const T& back() const { return at(size_ - 1); }

        /// No-op for static_vector since capacity is fixed.
        void shrink_to_fit() noexcept {}

        /// Resizes the vector to contain new_size elements.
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

        /// Constructs an element in-place at the end of the vector.
        template <class... A>
        T& emplace_back(A&&... a) {
            if (size_ >= capacity_) {
                throw OutOfMemory("Out of static memory");
            }
            T* slot = ::new (static_cast<void*>(data_ + size_)) T(std::forward<A>(a)...);
            ++size_;
            return *slot;
        }

        /// Destroys all elements and sets size to 0.
        void clear() noexcept {
            std::destroy(data_, data_ + size_);
            size_ = 0;
        }

        /// Returns a pointer to the underlying array.
        T* data() {
            return data_;
        }
        /// Returns a const pointer to the underlying array.
        const T* data() const noexcept { return data_; }

        /// Returns true if the vector contains no elements.
        bool empty() const {
            return size_ == 0;
        }

        /// Checks that n does not exceed the static capacity N.
        void reserve(std::size_t n) {
            if (n > N) {
                throw OutOfMemory("Out of static memory");
            }
        }

        /// Returns the number of elements in the vector.
        size_t size() const {
            return size_;
        }

        /// Returns the maximum number of elements the vector can hold.
        size_t capacity() const {
            return capacity_;
        }

        /// Returns an iterator to the beginning.
        T* begin() noexcept { return data_; }
        /// Returns an iterator to the end.
        T* end() noexcept { return data_ + size_; }

        /// Returns a const iterator to the beginning.
        const T* begin() const noexcept { return data_; }
        /// Returns a const iterator to the end.
        const T* end() const noexcept { return data_ + size_; }

        /// Returns a const iterator to the beginning.
        const T* cbegin() const noexcept { return begin(); }
        /// Returns a const iterator to the end.
        const T* cend() const noexcept { return end(); }

        /// Returns a reference to the element at index i without bounds checking.
        T& operator[](std::size_t i) noexcept { return data_[i]; }
        /// Returns a const reference to the element at index i without bounds checking.
        const T& operator[](std::size_t i) const noexcept { return data_[i]; }

        static_vector(const static_vector&) = delete;
        static_vector& operator=(const static_vector&) = delete;

        /// Destroys all elements in the vector.
        ~static_vector() {
            std::destroy(data_, data_ + size_);
        }
    };
}

