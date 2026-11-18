#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/development/python-modules/angr/tests/fixture.c"
#include <stdint.h>

__attribute__((noinline)) int choose(uint32_t value) {
    if (value == 0x1337U) {
        return 42;
    }
    return 7;
}

int main(int argc, char **argv) {
    (void)argv;
    return choose((uint32_t)argc);
}
