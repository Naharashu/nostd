#pragma once 



#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <new>
#include <ranges>
#include <stdexcept>
#include <utility>


namespace nostd {
    template<typename T, size_t N>
    class small_vector {
        static_assert(N>0);
        T* data_;
        size_t size_;
        size_t capacity_;
        alignas(T) std::byte inline_[N * sizeof(T)];

        T* inline_buf() noexcept {
            return std::launder(reinterpret_cast<T*>(inline_));
        }

        bool is_inline() const noexcept {
           return data_ == std::launder(reinterpret_cast<const T*>(inline_));
        }


        void grow(size_t n_size) {
            reserve(std::max(capacity_ * 2, n_size));
        }

        
        public:
        small_vector() noexcept : data_(inline_buf()), size_(0), capacity_(N) {}


        small_vector(small_vector& v) : small_vector() {
            reserve(v.size_);
            for(auto &x : v) {
                push_back(x);
            }
        }


        small_vector(std::initializer_list<T> l) : small_vector() {
            reserve(l.size());
            for (const auto& x : l) emplace_back(x);
        }

        small_vector(const T* v, size_t s) : small_vector() {
            reserve(s);
            for (size_t i = 0; i < s; ++i) emplace_back(v[i]);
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
            if (i >= size_) throw std::out_of_range("small_vector::at");
            return data_[i];
        }
        const T& at(std::size_t i) const {
            if (i >= size_) throw std::out_of_range("small_vector::at");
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

        void shrink_to_fit() {
            if (is_inline() || size_ == capacity_) return;
            if (size_ <= N) {
                T* old = data_;
                std::uninitialized_move(old, old + size_, inline_buf());
                std::destroy(old, old + size_);
                ::operator delete(old, std::align_val_t{alignof(T)});
                data_ = inline_buf();
                capacity_ = N;
            } else {
                T* p = static_cast<T*>(::operator new(size_ * sizeof(T), std::align_val_t{alignof(T)}));
                try {
                    std::uninitialized_move(data_, data_ + size_, p);
                } catch (...) {
                    ::operator delete(p, std::align_val_t{alignof(T)});
                    throw;
                }
                std::destroy(data_, data_ + size_);
                ::operator delete(data_, std::align_val_t{alignof(T)});
                data_ = p;
                capacity_ = size_;
            }
        }

        void resize(size_t new_size) {
            if(new_size < size_) {
                std::destroy(data_ + new_size, data_ + size_);
                size_ = new_size;
            }
            else if(new_size > size_) {
                if(new_size>capacity_) grow(new_size);
                std::uninitialized_value_construct(data_ + size_, data_ + new_size);
                size_ = new_size;
            }
        }

        template <class... A>
        T& emplace_back(A&&... a) {
            if (size_ == capacity_) {
                std::size_t new_cap = std::max<std::size_t>(capacity_ * 2, size_ + 1);
                T* p = static_cast<T*>(::operator new(new_cap * sizeof(T), std::align_val_t{alignof(T)}));
                T* slot = ::new (static_cast<void*>(p + size_)) T(std::forward<A>(a)...);
                try {
                    std::uninitialized_move(data_, data_ + size_, p);
                } catch (...) {
                    std::destroy_at(slot);
                    ::operator delete(p, std::align_val_t{alignof(T)});
                    throw;
                }
                std::destroy(data_, data_ + size_);
                if (!is_inline()) ::operator delete(data_, std::align_val_t{alignof(T)});
                data_ = p;
                capacity_ = new_cap;
                ++size_;
                return *slot;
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
            if (n <= capacity_) return;
            T* p = static_cast<T*>(::operator new(n * sizeof(T), std::align_val_t{alignof(T)}));
            try {
                std::uninitialized_move(data_, data_ + size_, p);
            } catch (...) {
                ::operator delete(p, std::align_val_t{alignof(T)});
                throw;
            }
            std::destroy(data_, data_ + size_);
            if (!is_inline())
                ::operator delete(data_, std::align_val_t{alignof(T)});
            data_ = p;
            capacity_ = n;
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



        small_vector(const small_vector&) = delete;
        small_vector& operator=(const small_vector&) = delete;


        ~small_vector() {
            std::destroy(data_, data_ + size_);
            if(!is_inline()) {
                ::operator delete(data_, std::align_val_t{alignof(T)});
            }
        }
    };
}

