#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/test/cc-wrapper/ldflags-main.c"
#include <stdio.h>

extern unsigned int foo(void);

int main(int argc, char **argv)
{
  if (foo() != 42) {
    return 1;
  }
  fprintf(stderr, "ok\n");
  return 0;
}
