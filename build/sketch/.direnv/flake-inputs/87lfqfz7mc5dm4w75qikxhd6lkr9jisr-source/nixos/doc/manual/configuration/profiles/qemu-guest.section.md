#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/.direnv/flake-inputs/87lfqfz7mc5dm4w75qikxhd6lkr9jisr-source/nixos/doc/manual/configuration/profiles/qemu-guest.section.md"
# QEMU Guest {#sec-profile-qemu-guest}

This profile contains common configuration for virtual machines running under
QEMU (using virtio).

It makes virtio modules available on the initrd and sets the system time from
the hardware clock to work around a bug in qemu-kvm.
