NoSTD - is collection of proposed headers and parts of C++ standard library. Requires C++20.

## Roadmap

[ ✅ ] <small_vector> - vector that uses small buffer with size of N, if it needs more than N elements of memory it allocates from heap

[ ✅ ] <static_vector> - vector with statically allocated buffer

[ ✅ ] <small_string> - same as small_vector but string

[ ✅ ] <ring_buffer> - FIFO buffer

[ ✅ ] <observer_ptr> - smart pointer that just says "im just watching this pointer", it will not delete memory

[ ✅ ] <fixed_point> - floating point representation using scalar integers

[ ✅ ] \<process> - run subprocess via single functions just like in Python (Unix only)

## Installation 

It's very simple! Firstly, clone the repository:

```
git clone https://github.com/Naharashu/nostd && cd nostd
```

Secondly, just run make:

```
sudo make install
```


> [!NOTE]
> if you want to uninstall nostd, run `sudo uninstall`


## Examples

Here some code examples:

1. **static_vector**

```js
#include <nostd/small_vector.h>

// ... in main:

nostd::small_vector<int, 4> v;
v.push_back(10);
v.push_back(42);
v.emplace_back(13);
v.push_back(100); // Last allocated element that used inline memory

v.push_back(1); // Reallocation to heap
```

2. **observer_ptr**

```js
#include <nosts/observer_ptr.h>

// ... in main:

int* p = new int(42);

nostd::observer_ptr<int> p(p); // it only watches 'p', it doesn't free it

if(!p) {
  throw std::runtime_error("error");
}
```

3. **ring_buffer**

```js
#included <nostd/ring_buffer.h>

// ... in main:

nostd::ring_buffer<int, 16> buf;
buf.push(42); // FIFO buffer
```
