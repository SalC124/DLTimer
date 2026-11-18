#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/test/auto-patchelf-hook-relativize-rpath/lib-baz.c"
#include <stdio.h>

extern unsigned int foo(void);

extern unsigned int baz(void)
{
    fprintf(stderr, "about to call foo()\n");
    fprintf(stderr, "foo returned %d\n", foo());
    return 0;
}
