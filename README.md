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
