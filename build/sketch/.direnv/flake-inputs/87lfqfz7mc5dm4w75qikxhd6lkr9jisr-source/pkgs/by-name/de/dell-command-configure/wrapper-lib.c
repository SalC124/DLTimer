#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/by-name/de/dell-command-configure/wrapper-lib.c"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static const char from[] =  "/usr/lib/ext/dell/omreg.cfg";
static const char to[] = "@to@";

int access_wrapper(const char *fn, int mode)
{
	if (!strcmp(fn, from)) {
		printf("access_wrapper.c: Replacing path '%s' with '%s'\n", from, to);
		fn = to;
	}
	return access(fn, mode);
}

FILE* fopen_wrapper(const char* fn, const char* mode)
{
	if (!strcmp(fn, from)) {
		printf("fopen_wrapper.c: Replacing path '%s' with '%s'\n", from, to);
		fn = to;
	}
	return fopen(fn, mode);
}
