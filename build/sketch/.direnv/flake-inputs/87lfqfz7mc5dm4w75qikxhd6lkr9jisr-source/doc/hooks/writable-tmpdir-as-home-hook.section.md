#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/doc/hooks/writable-tmpdir-as-home-hook.section.md"
# writableTmpDirAsHomeHook {#writableTmpDirAsHomeHook}

This setup hook provides a writable home directory for packages that require it.

To use, just add the hook to the `nativeBuildInputs` (or `nativeCheckInputs`, `nativeInstallCheckInputs`, etc.) of the package.
