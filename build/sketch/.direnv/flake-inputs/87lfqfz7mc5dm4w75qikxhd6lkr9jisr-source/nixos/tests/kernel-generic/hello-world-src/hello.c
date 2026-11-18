#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/nixos/tests/kernel-generic/hello-world-src/hello.c"
// SPDX-License-Identifier: MIT
#include <linux/module.h>
#include <linux/printk.h>

static int hello(void)
{
	pr_info("Hello world!");
	return 0;
}
module_init(hello);

static void goodbye(void)
{
	pr_info("Goodbye");
}
module_exit(goodbye);

MODULE_LICENSE("MIT");
