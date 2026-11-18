#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/os-specific/cygwin/cygwin-dll-link-hook/tests/user32-dll/peek.c"
#include <windows.h>

int peek()
{
				MSG msg;
				PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE);
}
