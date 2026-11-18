#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/test/make-binary-wrapper/argv0/argv0.c"
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    argv[0] = "alternative-name";
    return execv("/send/me/flags", argv);
}
