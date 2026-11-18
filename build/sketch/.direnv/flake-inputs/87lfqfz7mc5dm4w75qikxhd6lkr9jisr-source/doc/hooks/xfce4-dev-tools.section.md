#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/doc/hooks/xfce4-dev-tools.section.md"
# `xfce4-dev-tools` {#xfce4-dev-tools}

This setup hook adds an `xdtAutogenPhase` that runs `xdt-autogen` before configure.

Use this hook for Xfce packages that need `xdt-autogen` before configure.
Add `xfce4-dev-tools` to `nativeBuildInputs` to enable the phase.

```nix
{
  nativeBuildInputs = [ xfce4-dev-tools ];
}
```

[]{#dontUseXdtAutogenPhase} Disable this behavior by setting `dontUseXdtAutogenPhase` to `true`.
