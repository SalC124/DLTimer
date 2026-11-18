#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/test/make-binary-wrapper/invalid-env/invalid-env.c"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define assert_success(e) do { if ((e) < 0) { perror(#e); abort(); } } while (0)

int main(int argc, char **argv) {
    putenv("==TEST1");
    #error Illegal environment variable name `=` (cannot contain `=`)
    assert_success(setenv("", "TEST2", 0));
    #error Environment variable name can't be empty.
    argv[0] = "/send/me/flags";
    return execv("/send/me/flags", argv);
}
