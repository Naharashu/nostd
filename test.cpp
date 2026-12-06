#include <iostream>

#include <nostd/small_vector>


int main() {
    nostd::small_vector<int, 16> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    nostd::small_vector<int, 4> vx{1,2,3,4};

    for(auto &x : v) {
        std::cout << x << '\n';
    }

    std:std::string s;

    return 0;
}