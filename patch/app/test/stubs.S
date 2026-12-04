/* Entry stubs at fixed addresses (0x600000 + 0x20*n). The patched firmware image jumps here (j) in place of
 * some firmware functions; each stub switches gp to the harness's own, calls the C model, and returns to the
 * firmware with the firmware's gp restored (pop25 restores gp and lp). Order = tools/sim_app_vfx.sh. */
        .section .stubs, "ax"
        .macro STUB name, cfn
        .balign 0x20
        .global \name
\name:
        push25  $r6, #0
        la      $gp, _SDA_BASE_
        jal     \cfn
        pop25   $r6, #0
        .endm

        STUB stub_malloc, c_malloc      /* 0x600000  FUN_0005cfc8 */
        STUB stub_send,   c_send        /* 0x600020  FUN_00015480 */
        STUB stub_wait,   c_wait        /* 0x600040  FUN_000467a2 */
        STUB stub_preset, c_preset      /* 0x600060  FUN_00044e92 */
        STUB stub_free,   c_free        /* 0x600080  FUN_0005cfd8 */
        STUB stub_delay,  c_delay       /* 0x6000A0  FUN_0005cb88 */
        STUB stub_usbtx,  c_usb_send    /* 0x6000C0  FUN_000432a2 */

/* u32 call_fw(fn, a0, a1, a2): call firmware code with the firmware's gp (0x20011658). */
        .balign 0x20
        .global call_fw
call_fw:                                /* 0x6000E0 */
        push25  $r6, #0
        move    $r6, $r0
        move    $r0, $r1
        move    $r1, $r2
        move    $r2, $r3
        sethi   $gp, 0x20011
        ori     $gp, $gp, 0x658
        jral    $r6
        pop25   $r6, #0
