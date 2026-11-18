#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/doc/packages/nrfutil.section.md"
# nrfutil {#sec-nrfutil}

nrfutil can be built with its installables as following:

```nix
(nrfutil.withExtensions [
  "nrfutil-completion"
  "nrfutil-device"
  "nrfutil-trace"
])
```

Keep in mind that all installables might not be available for every supported platform.
