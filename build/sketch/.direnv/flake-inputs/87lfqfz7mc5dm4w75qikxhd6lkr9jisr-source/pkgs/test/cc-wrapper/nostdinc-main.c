#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/test/cc-wrapper/nostdinc-main.c"
// This one should not come from libc because of -nostdinc
#include <stdio.h>

int main(int argc, char *argv[]) {
  // provided by our own stdio.h
  foo();
  return 0;
}
