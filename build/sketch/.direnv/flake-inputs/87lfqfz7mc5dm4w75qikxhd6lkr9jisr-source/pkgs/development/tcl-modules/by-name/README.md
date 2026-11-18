#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/pkgs/development/tcl-modules/by-name/README.md"
# Name-based Tcl package directories

The structure of this directory is identical to the one described in
[/pkgs/by-name/README.md](../../../by-name/README.md).
The only difference is the scope:

```nix
{
  lib,
  # You can get tclPackages attributes directly
  mkTclDerivation,
  tcllib,
}:

mkTclDerivation {
  # ...
}
```
