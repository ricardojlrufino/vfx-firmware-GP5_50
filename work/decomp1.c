// ===== FUN_ram_0001966a @ ram:0001966a size 62
// callers: [ram:0001976a (FUN_ram_00019768), ram:00019776 (FUN_ram_00019774), ram:00019798 (FUN_ram_00019782), ram:000197ae (FUN_ram_000197ac), ram:000197be (FUN_ram_000197bc), ram:000197d4 (FUN_ram_000197ca), ram:0001983a (FUN_ram_0001982e), ram:000198a6 (FUN_ram_000198a2), ram:000198c8 (FUN_ram_000198c4), ram:000198f6 (FUN_ram_000198f2), ram:00019924 (FUN_ram_0001991e)]

int FUN_ram_0001966a(uint param_1,uint param_2)

{
  int iVar1;
  int unaff_gp;
  
  iVar1 = *(int *)(unaff_gp + -0xc8c4);
  if (iVar1 == 0) {
    return 0;
  }
  if (*(byte *)(iVar1 + 0x13) <= param_1) {
    return 0;
  }
  if (**(uint **)(unaff_gp + -0x35fc + param_1 * 4) <= param_2) {
    param_2 = 0;
  }
  return *(int *)(*(int *)(iVar1 + param_1 * 4 + 0x14) + param_2 * 4 + 0x1a0004) + 0x1a0000;
}


// ===== FUN_ram_000197ca @ ram:000197ca size 100
// callers: [ram:00043a28 (FUN_ram_00043a02)]

undefined4 FUN_ram_000197ca(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int unaff_gp;
  
  iVar1 = FUN_ram_0001966a();
  if (iVar1 == 0) {
    FUN_ram_000d0de8(param_3,&DAT_ram_000d721c,param_4);
    return 1;
  }
  iVar2 = FUN_ram_000197bc(param_1,param_2);
  FUN_ram_000d0de8(param_3,*(ushort *)(iVar1 + 0xc) + 0x1a0010 +
                           *(int *)(*(int *)(*(int *)(unaff_gp + -0xc8c4) + param_1 * 4 + 0x14) +
                                    param_2 * 4 + 0x1a0004) + iVar2 * 0x18,param_4);
  return 0;
}


// ===== FUN_ram_0001982e @ ram:0001982e size 116
// callers: [ram:00043a5c (FUN_ram_00043a44)]

undefined4
FUN_ram_0001982e(int param_1,int param_2,uint param_3,undefined4 param_4,undefined4 param_5)

{
  int iVar1;
  int iVar2;
  int unaff_gp;
  
  iVar1 = FUN_ram_0001966a();
  if ((iVar1 == 0) || (*(byte *)(iVar1 + 8) <= param_3)) {
    FUN_ram_000d0de8(param_4,s_exit_stopped_OK___ram_00141dbc + 0x10,param_5);
    return 1;
  }
  iVar2 = FUN_ram_000197bc(param_1,param_2);
  FUN_ram_000d0de8(param_4,*(ushort *)(iVar1 + param_3 * 0x18 + 0x12) + 0x1a0010 +
                           *(int *)(*(int *)(*(int *)(unaff_gp + -0xc8c4) + param_1 * 4 + 0x14) +
                                    param_2 * 4 + 0x1a0004) + iVar2 * 0x18,param_5);
  return 0;
}


// ===== FUN_ram_0001737a @ ram:0001737a size 40
// callers: [ram:000173fa (FUN_ram_000173f8), ram:00022996 (FUN_ram_00022986), ram:00028294 (FUN_ram_0002821c), ram:000283d8 (FUN_ram_0002830e)]

void FUN_ram_0001737a(void)

{
  int iVar1;
  undefined4 uVar2;
  int unaff_gp;
  
  iVar1 = FUN_ram_00046d28();
  if (iVar1 == 1) {
    uVar2 = 1800000;
  }
  else if (iVar1 == 0) {
    uVar2 = 300000;
  }
  else {
    if (iVar1 != 2) {
      return;
    }
    uVar2 = 0xffffffff;
  }
  *(undefined4 *)(unaff_gp + -0xc95c) = uVar2;
  return;
}


// ===== FUN_ram_00049a72 @ ram:00049a72 size 86
// callers: [ram:00049aca (FUN_ram_00049ac8)]

undefined4 FUN_ram_00049a72(void)

{
  int unaff_gp;
  
  FUN_ram_000d0c6c(unaff_gp + -0xadc,0,0x160);
  *(int *)(unaff_gp + -0xcac8) = unaff_gp + -0xad4;
  *(int *)(unaff_gp + -0xcad0) = unaff_gp + -0xa3c;
  *(int *)(unaff_gp + -0xcacc) = unaff_gp + -0x998;
  *(int *)(unaff_gp + -0xcac4) = unaff_gp + -0x988;
  *(undefined4 *)(unaff_gp + -0xa3c) = 0x1d0000;
  *(undefined2 *)(unaff_gp + -0xa36) = 0x80;
  *(undefined4 *)(unaff_gp + -0xa30) = 0x1d1000;
  *(undefined2 *)(unaff_gp + -0xa2a) = 0x80;
  *(undefined2 *)(unaff_gp + -0xace) = 0x80;
  *(undefined4 *)(unaff_gp + -0xad4) = 0x1d2000;
  return 1;
}


