#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/test/cc-wrapper/atomics.cc"
#include <atomic>
#include <cstdint>

int main()
{
  std::atomic_int x = {0};
  return !std::atomic_is_lock_free(&x);
}
