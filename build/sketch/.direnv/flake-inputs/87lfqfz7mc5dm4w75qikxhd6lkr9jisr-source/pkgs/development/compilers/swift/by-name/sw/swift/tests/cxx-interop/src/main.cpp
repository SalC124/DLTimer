#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/development/compilers/swift/by-name/sw/swift/tests/cxx-interop/src/main.cpp"
#include <iostream>

#include "Check-SwiftStruct.h"

int main() {
    auto swiftStruct = Check::SwiftStruct::init("Hello, C++!");
    std::cout << swiftStruct.getHello() << std::endl;
}
