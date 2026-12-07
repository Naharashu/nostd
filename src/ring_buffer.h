#pragma once 
#include <cstddef>
#include <utility>

namespace nostd {
    template<typename T, size_t N>
    class ring_buffer {
        static_assert(N > 0, "size of ring buffer must be greater than 0");
        T buf[N]{};
        size_t head = 0;
        size_t tail = 0;
        size_t index = 0;
        public:
        
        void push(const T& val) {
            buf[tail] = val;
            tail = (tail + 1) % N;
            if(index == N) head = (head + 1) % N;
            else ++index;
        }

        T pop() {
            if(index==0) return {};
            T val = std::move(buf[head]);
            head = (head + 1) % N;
            --index;
            return val;
        }

        const T& at(size_t indx) const {
            return buf[(head+indx)%N];
        }

        const T& front() const {
            return buf[head];
        }

        const T& back() const noexcept {
            return buf[(tail == 0 ? N : tail) - 1];
        }

        size_t size() const noexcept {
            return index;
        }

        bool empty() const noexcept {
            return index == 0;
        }

        bool full() const noexcept {
            return index == N;
        }
    };
}

