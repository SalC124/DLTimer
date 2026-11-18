#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/doc/hooks/guileImportsCheckHook.section.md"
# `guileImportsCheckHook` {#guileImportsCheckHook}

This hook checks if a guile package can be imported. The hook is automatically
propagated by `guile`, so using it is as simple as:

```nix
{
  lib,
  stdenv,
  guile,
  # ...
}:

stdenv.mkDerivation (finalAttrs: {
  # ...

  nativeBuildInputs = [ guile ];

  guileImportsCheck = [
    "package"
  ];

  # ...
})
```

The `guileImportsCheckHook` package can also included manually in
`nativeBuildInputs` if one desires.
