#include <iostream>

#include "small_vector"


int main() {
    nostd::small_vector<int, 16> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    for(auto &x : v) {
        std::cout << x << '\n';
    }

    return 0;
}