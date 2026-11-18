#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/doc/hooks/nodejs-install-executables.section.md"
# nodejsInstallExecutables {#nodejs-install-executables}

Hook for wrapping Node.js executables.
Primarily created for a multi-language environment.

## Examples {#nodejs-install-executables-example}

[](#npm-build-hook-example-snippet)

## Variables controlling `nodejsInstallExecutables` {#nodejs-install-executables-variables}

### `nodejsInstallExecutables` Exclusive Variables {#nodejs-install-executables-exclusive-variables}

#### `makeWrapperArgs` {#nodejs-install-executables-wrapper-args}

Flags to pass to the call to [`makeWrapper`](#fun-makeWrapper).
To avoid double-wrapping, this flag can also be accessed in Bash.

```nix
stdenv.mkDerivation (finalAttrs: {
  #...
  dontWrapGApps = true;

  postInstall = ''
    makeWrapperArgs+=("''${gappsWrapperArgs[@]}")
  '';
  #...
})
```
