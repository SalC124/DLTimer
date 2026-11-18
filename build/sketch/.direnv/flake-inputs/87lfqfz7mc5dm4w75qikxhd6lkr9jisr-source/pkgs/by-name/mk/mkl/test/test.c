#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/by-name/mk/mkl/test/test.c"
#include <assert.h>

#include <mkl_cblas.h>

int main() {
  float u[] = {1., 2., 3.};
  float v[] = {4., 5., 6.};

  float dp = cblas_sdot(3, u, 1, v, 1);

  assert(dp == 32.);
}
