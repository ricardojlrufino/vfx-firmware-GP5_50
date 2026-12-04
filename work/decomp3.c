// ===== FUN_ram_000196d8 @ ram:000196d8 size 98
// callers: [ram:0004c02a (FUN_ram_0004beae)]

undefined4 FUN_ram_000196d8(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  int *piVar13;
  int unaff_gp;
  
  piVar13 = (int *)(unaff_gp + -0xc8c4);
  iVar1 = FUN_ram_000196a8();
  if (iVar1 == 0) {
    uVar4 = 1;
  }
  else {
    puVar2 = (undefined4 *)*piVar13;
    uVar4 = param_1[1];
    uVar5 = param_1[2];
    uVar6 = param_1[3];
    uVar7 = param_1[4];
    uVar8 = param_1[5];
    uVar9 = param_1[6];
    uVar10 = param_1[7];
    uVar11 = param_1[8];
    uVar12 = param_1[9];
    *puVar2 = *param_1;
    puVar2[1] = uVar4;
    puVar2[2] = uVar5;
    puVar2[3] = uVar6;
    puVar2[4] = uVar7;
    puVar2[5] = uVar8;
    puVar2[6] = uVar9;
    puVar2[7] = uVar10;
    puVar2[8] = uVar11;
    puVar2[9] = uVar12;
    uVar4 = param_1[0xb];
    uVar5 = param_1[0xc];
    uVar6 = param_1[0xd];
    uVar7 = param_1[0xe];
    puVar2[10] = param_1[10];
    puVar2[0xb] = uVar4;
    puVar2[0xc] = uVar5;
    puVar2[0xd] = uVar6;
    puVar2[0xe] = uVar7;
    if (10 < *(byte *)(*piVar13 + 0x13)) {
      *(undefined1 *)(*piVar13 + 0x13) = 10;
    }
    for (iVar1 = 0; iVar1 < (int)(uint)*(byte *)(*piVar13 + 0x13); iVar1 = iVar1 + 1) {
      puVar3 = *(undefined4 **)(unaff_gp + -0x35fc + iVar1 * 4);
      puVar2 = (undefined4 *)(*(int *)(*piVar13 + iVar1 * 4 + 0x14) + (int)param_1);
      uVar4 = puVar2[1];
      *puVar3 = *puVar2;
      puVar3[1] = uVar4;
    }
    uVar4 = 0;
  }
  return uVar4;
}


// ===== FUN_ram_00019746 @ ram:00019746 size 34
// callers: [ram:00019788 (FUN_ram_00019782), ram:000439ac (FUN_ram_00043996)]

undefined4 FUN_ram_00019746(uint param_1)

{
  int unaff_gp;
  
  if (*(int *)(unaff_gp + -0xc8c4) == 0) {
    return 0;
  }
  if (param_1 < *(byte *)(*(int *)(unaff_gp + -0xc8c4) + 0x13)) {
    return **(undefined4 **)(unaff_gp + -0x35fc + param_1 * 4);
  }
  return 0;
}


// ===== FUN_ram_000199b0 @ ram:000199b0 size 46
// callers: [ram:00043a12 (FUN_ram_00043a02)]

undefined4 FUN_ram_000199b0(uint param_1,undefined4 param_2,int param_3)

{
  int unaff_gp;
  
  if (param_1 < 0x29) {
    FUN_ram_000d0b90(param_2,unaff_gp + param_1 * 0x48 + -0x35ca,
                     param_3 * (uint)(param_3 < 0x10) | (uint)(0xf < param_3) * 0x10);
    return 0;
  }
  return 1;
}


// ===== FUN_ram_00019d62 @ ram:00019d62 size 46
// callers: [ram:00043a22 (FUN_ram_00043a02)]

undefined4 FUN_ram_00019d62(uint param_1,undefined4 param_2,int param_3)

{
  int unaff_gp;
  
  if (param_1 < 0x50) {
    FUN_ram_000d0b90(param_2,unaff_gp + param_1 * 0x48 + -0x2a3e,
                     param_3 * (uint)(param_3 < 0x10) | (uint)(0xf < param_3) * 0x10);
    return 0;
  }
  return 1;
}


