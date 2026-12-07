#pragma once 
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>
#include <compare> 

namespace nostd {
    template<typename T>
    class observer_ptr {
        T* ptr_ = nullptr;

        public:
        observer_ptr() : ptr_(nullptr) {}
        explicit observer_ptr(T* p) : ptr_(p) {}
        explicit observer_ptr(std::nullptr_t) : ptr_(nullptr) {}


        T* get() const noexcept {
            return ptr_;
        }

        std::add_lvalue_reference_t<T> operator*() const {
            return *ptr_;
        }

        explicit operator bool() const {
            return ptr_!=nullptr;
        }

        T* operator ->() const noexcept {
            return ptr_;
        }

        explicit operator T*() const noexcept {
            return ptr_;
        }

        T* release() {
            return std::exchange(ptr_, nullptr);
        }

        void reset(T* newptr = nullptr) {
            ptr_ = newptr;
        }
    };
    

    template <typename T, typename U>
    constexpr bool operator==(observer_ptr<T> lhs, observer_ptr<U> rhs) noexcept {
        return lhs.get() == rhs.get();
    }

    template <typename T, typename U>
    constexpr auto operator<=>(observer_ptr<T> lhs, observer_ptr<U> rhs) noexcept {
        return lhs.get() <=> rhs.get();
    }

    template <typename T>
    constexpr bool operator==(observer_ptr<T> p, std::nullptr_t) noexcept {
        return p.get() == nullptr;
    }

    template <typename T>
    constexpr auto operator<=>(observer_ptr<T> p, std::nullptr_t) noexcept {
        return p.get() <=> static_cast<T*>(nullptr);
    }

    template<typename T>
    constexpr observer_ptr<T> make_observer(T* p) noexcept {
        return observer_ptr<T>(p);
    }

    template<typename T>
    constexpr void swap(observer_ptr<T>& a, observer_ptr<T>& b) noexcept {
        observer_ptr<T> c = a;
        a.reset(b.get());
        b.reset(c.get());
    }

}
