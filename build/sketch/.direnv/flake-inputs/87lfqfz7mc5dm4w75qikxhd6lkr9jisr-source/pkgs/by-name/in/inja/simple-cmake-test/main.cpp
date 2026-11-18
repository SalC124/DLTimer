#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/by-name/in/inja/simple-cmake-test/main.cpp"
#include <inja/inja.hpp>
#include <iostream>
#include <nlohmann/json.hpp>

int main() {
  nlohmann::json data = {{"name", "world"}};
  inja::render_to(std::cout, "Hello {{ name }}!", data);
}
