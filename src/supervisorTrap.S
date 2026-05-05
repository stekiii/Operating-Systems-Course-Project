.extern _ZN5Riscv20handleSupervisorTrapEv

.align 4
.global _ZN5Riscv14supervisorTrapEv
.type _ZN5Riscv14supervisorTrapEv, @function
_ZN5Riscv14supervisorTrapEv:

    addi sp, sp, -256

    .irp index, 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    sd x\index, \index * 8(sp)
    .endr

    sd x10, 0 * 8(sp)

    call _ZN5Riscv20handleSupervisorTrapEv

    csrr t0, scause
    addi t1, t0, -8
    beqz t1, cond

    addi t1, t0, -9
    beqz t1, cond
    j loadfromstack

cond:

    ld t0, 0 * 8(sp)
    addi t1, t0, -0x13
    beqz t1, loadfromstack

    addi t1, t0, -0x42
    beqz t1, loadfromstack
    j loadrest

loadfromstack:

    ld x10, 10 * 8(sp)

loadrest:

    .irp index, 1,2,3,4,5,6,7,8,9,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    ld x\index, \index * 8(sp)
    .endr

    addi sp, sp, 256

    sret