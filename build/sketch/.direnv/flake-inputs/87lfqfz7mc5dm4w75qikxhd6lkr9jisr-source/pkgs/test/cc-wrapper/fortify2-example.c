#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/test/cc-wrapper/fortify2-example.c"
/* an example that should be protected by FORTIFY_SOURCE=2 but
 * not FORTIFY_SOURCE=1 */
#include <stdio.h>
#include <string.h>

struct buffer_with_pad {
    char buffer[7];
    char pad[25];
};

int main(int argc, char *argv[]) {
    struct buffer_with_pad b;
    strcpy(b.buffer, argv[1]);
    puts(b.buffer);
    return 0;
}
