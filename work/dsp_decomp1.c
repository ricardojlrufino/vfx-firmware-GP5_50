// ===== FUN_0000b18c @ 0000b18c size 388
// callers: []

void FUN_0000b18c(int param_1,uint param_2,int param_3,int param_4,int param_5)

{
  float fVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  uint in_fpscr;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  
  iVar7 = param_2 << 2;
  *(int *)(param_1 + 0x18) = param_5;
  if (param_3 == 0) {
    if (param_5 == 0) {
      uVar8 = FUN_00009a18(iVar7);
      *(undefined4 *)(param_1 + 0xc) = uVar8;
    }
    else {
      uVar8 = FUN_00009a18(iVar7);
      *(undefined4 *)(param_1 + 0x10) = uVar8;
    }
  }
  else if (param_5 == 0) {
    *(int *)(param_1 + 0xc) = param_3;
  }
  else {
    *(int *)(param_1 + 0x10) = param_3;
  }
  if (param_4 == 0) {
    uVar8 = FUN_00009a18(iVar7);
    *(undefined4 *)(param_1 + 0x14) = uVar8;
  }
  else {
    *(int *)(param_1 + 0x14) = param_4;
  }
  *(uint *)(param_1 + 4) = param_2;
  *(undefined4 *)(param_1 + 8) = 0;
  iVar7 = 1;
  if (1 < (int)param_2) {
    do {
      iVar7 = iVar7 * 2;
      *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
    } while (iVar7 < (int)param_2);
  }
  iVar7 = 0;
  if (0 < (int)param_2) {
    uVar6 = param_2 & 1;
    if (uVar6 != 0) {
      **(undefined4 **)(param_1 + 0x14) = 0;
    }
    uVar4 = (uint)(uVar6 != 0);
    for (; (int)uVar6 < (int)param_2; uVar6 = uVar6 + 2) {
      *(uint *)(*(int *)(param_1 + 0x14) + uVar4 * 4) = uVar4;
      *(uint *)(*(int *)(param_1 + 0x14) + (uVar4 + 1) * 4) = uVar4 + 1;
      uVar4 = uVar4 + 2;
    }
  }
  iVar2 = 0;
  if (0 < (int)(param_2 - 1)) {
    while( true ) {
      iVar5 = (int)param_2 / 2;
      if (iVar5 <= iVar7) {
        do {
          iVar7 = iVar7 - iVar5;
          iVar5 = iVar5 / 2;
        } while (iVar5 <= iVar7);
      }
      iVar2 = iVar2 + 1;
      iVar7 = iVar7 + iVar5;
      if ((int)(param_2 - 1) <= iVar2) break;
      if (iVar2 < iVar7) {
        iVar5 = *(int *)(param_1 + 0x14);
        uVar8 = *(undefined4 *)(iVar5 + iVar2 * 4);
        *(undefined4 *)(iVar5 + iVar2 * 4) = *(undefined4 *)(iVar5 + iVar7 * 4);
        *(undefined4 *)(*(int *)(param_1 + 0x14) + iVar7 * 4) = uVar8;
      }
    }
  }
  iVar7 = DAT_0000b314;
  fVar1 = DAT_0000b310;
  uVar6 = param_2;
  if (param_2 != 1) {
    do {
      uVar6 = (int)uVar6 / 2;
    } while (uVar6 != 1);
    if ((int)param_2 < 1) {
      return;
    }
  }
  iVar2 = 0;
  iVar5 = 0;
  uVar6 = param_2;
  do {
    iVar3 = iVar2 / (int)param_2;
    iVar10 = iVar2 - iVar3 * param_2;
    iVar9 = (int)*(short *)(iVar7 + iVar3 * 2 + 2);
    if (*(int *)(param_1 + 0x18) == 0) {
      iVar3 = (int)*(short *)(iVar7 + iVar3 * 2);
      *(int *)(*(int *)(param_1 + 0xc) + iVar5 * 4) =
           iVar3 + ((iVar9 - iVar3) * iVar10) / (int)param_2;
    }
    else {
      iVar3 = (int)*(short *)(iVar7 + iVar3 * 2);
      fVar15 = (float)VectorSignedToFloat(iVar9,(byte)(in_fpscr >> 0x16) & 3);
      fVar11 = (float)VectorSignedToFloat(iVar3,(byte)(in_fpscr >> 0x16) & 3);
      fVar12 = (float)VectorSignedToFloat(iVar10,(byte)(in_fpscr >> 0x16) & 3);
      fVar13 = (float)VectorSignedToFloat(param_2,(byte)(in_fpscr >> 0x16) & 3);
      fVar14 = (float)VectorSignedToFloat(iVar3,(byte)(in_fpscr >> 0x16) & 3);
      *(float *)(*(int *)(param_1 + 0x10) + iVar5 * 4) =
           (((fVar15 - fVar11) * fVar12) / fVar13 + fVar14) * fVar1;
    }
    iVar5 = iVar5 + 1;
    iVar2 = iVar2 + 0x200;
    uVar6 = uVar6 - 1;
  } while (uVar6 != 0);
  return;
}


// no function at 0xdf20
