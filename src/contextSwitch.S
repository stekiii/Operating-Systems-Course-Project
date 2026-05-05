.global _ZN7_thread13contextSwitchEPNS_7ContextES1_
.type _ZN7_thread13contextSwitchEPNS_7ContextES1_, @function
_ZN7_thread13contextSwitchEPNS_7ContextES1_:

    sd ra, 0 * 8(a0)
    sd sp, 1 * 8(a0)
    csrr ra, sstatus
    sd ra, 2 * 8(a0)
    csrr ra, sepc
    sd ra, 3 * 8(a0)

    ld ra, 3 * 8(a1)
    beqz ra, skipsepcsstatus

    csrw sepc, ra
    ld ra, 2 * 8(a1)
    csrw sstatus, ra

skipsepcsstatus:
    ld sp, 1 * 8(a1)
    ld ra, 0 * 8(a1)

    ret