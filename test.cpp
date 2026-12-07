#include "src/process.h"
#include "src/small_string.h"
#include <iostream>

#include "src/small_vector.h"


int main() {
    nostd::small_vector<int, 16> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    nostd::small_vector<int, 4> vx{1,2,3,4};

    for(auto &x : v) {
        std::cout << x << '\n';
    }

    nostd::process::run("echo", {"hello from C++ using process"});

    nostd::small_string<12> s = "hi\n";

    std::cout << s.c_str();

    return 0;
}