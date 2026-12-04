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


// ===== FUN_ram_000491fe @ ram:000491fe size 56
// callers: [ram:00049340 (FUN_ram_0004933e)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_ram_000491fe(void)

{
  int iVar1;
  int unaff_gp;
  
  iVar1 = *(int *)(unaff_gp + -0xcad4);
  *(undefined1 *)(iVar1 + 0x24) = 0;
  *(undefined1 *)(iVar1 + 0x25) = 0;
  *(undefined2 *)(iVar1 + 0x26) = 0x78;
  *(undefined4 *)(iVar1 + 0x28) = _DAT_ram_000d4140;
  FUN_ram_0001786c(0x1b0000);
  FUN_ram_00017a16(0x1b8000);
  return;
}


// ===== FUN_ram_0006f462 @ ram:0006f462 size 738
// callers: [ram:0006c68c (FUN_ram_0006c496)]

/* WARNING: Control flow encountered bad instruction data */

undefined4 FUN_ram_0006f462(int param_1,int param_2)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  uint uVar9;
  undefined *puVar10;
  byte *pbVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  uint uVar19;
  char *pcVar20;
  short *psVar21;
  int iVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  undefined4 uVar26;
  undefined4 uVar27;
  
  iVar6 = param_1 + 0x1000;
  if ((param_2 == 1) && (*(int *)(param_1 + 0x15e0) == 1)) {
    iVar13 = param_1 + 0x156c;
  }
  else {
    iVar13 = iVar6 + param_2 * 0x3a + 0x56c;
  }
  iVar16 = param_1 + param_2 * 4;
  if (*(int *)(iVar16 + 0x18c8) == 0) {
    return 0;
  }
  if (*(char *)(iVar13 + 1) == '\x02') {
    puVar10 = &DAT_ram_00163da4 + *(int *)(&DAT_ram_00163e3c + *(int *)(param_1 + 0x1568) * 4) * 2;
    iVar22 = 0x80;
  }
  else {
    puVar10 = &DAT_ram_00163ae8 + *(int *)(&DAT_ram_00163d74 + *(int *)(param_1 + 0x1568) * 4) * 2;
    iVar22 = 0x400;
  }
  iVar5 = iVar6 + param_2 * 0x1000 + 0xd38;
  pcVar7 = (char *)(iVar6 + param_2 * 0x78 + 0x7c4);
  bVar1 = false;
  if (*(int *)(param_1 + 0x5d60) == 1) {
    bVar1 = *(int *)(param_1 + 0x15e0) == 1;
  }
  uVar27 = fmtsr(param_2 * 0x78);
  uVar24 = fmtsr(0x15e40c);
  fmtsr(0xc000000);
  fmtsr(0x3fffffff);
  uVar14 = 0;
  iVar8 = 0;
  do {
    if ((int)(uint)*(byte *)(iVar13 + 0x31) <= iVar8) {
      iVar6 = 0;
      for (; (uVar14 & 0x80000000) == 0; uVar14 = uVar14 << 1 | 1) {
        iVar6 = iVar6 + 1;
      }
      if (iVar6 + -1 < *(int *)(iVar16 + 0x1d30)) {
        *(int *)(iVar16 + 0x1d30) = iVar6 + -1;
      }
      return 0;
    }
    uVar23 = fmtsr(0xc0000000);
    fmtsr(0x60000000);
    for (iVar17 = 0; iVar17 < (int)(uint)*(byte *)(iVar13 + iVar8 + 0x32); iVar17 = iVar17 + 1) {
      uVar12 = iVar8 * (uint)*(byte *)(iVar13 + 3);
      iVar3 = iVar6 + ((int)uVar12 >> 3);
      pbVar11 = (byte *)(iVar3 + 0x8b9);
      fmtsr(2);
      fmtsr(0x10);
      fmtsr(0x1f);
      uVar25 = fmtsr(param_1 + 0x2d38);
      uVar26 = fmtsr(param_1 + 0x1d38);
      uVar12 = uVar12 & 7;
      uVar9 = (int)(uint)*(byte *)(iVar3 + 0x8b8) >> uVar12 & 0xff;
      pcVar20 = pcVar7;
      psVar21 = (short *)(puVar10 + 2);
      while( true ) {
        uVar19 = (uint)*(byte *)(iVar13 + 3);
        iVar3 = (int)pcVar20 - (int)pcVar7;
        if ((int)uVar19 <= iVar3) break;
        cVar2 = *pcVar20;
        pcVar20 = pcVar20 + 1;
        iVar15 = (int)*psVar21 - (int)psVar21[-1];
        if (cVar2 == '\r') {
          if (param_2 == 0) {
            for (iVar4 = 0; iVar4 < iVar15; iVar4 = iVar4 + 1) {
              iVar18 = *(int *)(param_1 + 0x18d0) * 0x19660d + 0x3c6ef35f;
              *(int *)(param_1 + 0x18d0) = iVar18;
              *(int *)(iVar5 + iVar4 * 4) = iVar18 >> 0x10;
            }
            if ((bVar1) &&
               (*(char *)(iVar6 + iVar3 + iVar8 * (uint)*(byte *)(iVar13 + 3) + 0x83c) == '\r')) {
              iVar4 = fmfsr(uVar26);
              iVar3 = 0;
              iVar18 = fmfsr(uVar25);
              for (; iVar3 < iVar15; iVar3 = iVar3 + 1) {
                *(undefined4 *)(iVar18 + (iVar5 - iVar4) + iVar3 * 4) =
                     *(undefined4 *)(iVar5 + iVar3 * 4);
              }
            }
            goto LAB_ram_0006f612;
          }
          if (bVar1) {
            if (*(char *)(iVar6 + iVar3 + iVar8 * uVar19 + 0x7c4) != '\r') {
LAB_ram_0006f68a:
              iVar3 = 0;
              goto LAB_ram_0006f68c;
            }
            if (*(int *)(param_1 + 0x18b4) == 1) {
              if ((uVar9 & 1) == 0) {
                iVar3 = 0;
                goto LAB_ram_0006f68c;
              }
            }
            else if (*(int *)(param_1 + 0x18b4) != 2) goto LAB_ram_0006f68a;
          }
          else {
            iVar3 = 0;
LAB_ram_0006f68c:
            for (; iVar3 < iVar15; iVar3 = iVar3 + 1) {
              iVar4 = *(int *)(param_1 + 0x18d0) * 0x19660d + 0x3c6ef35f;
              *(int *)(param_1 + 0x18d0) = iVar4;
              *(int *)(iVar5 + iVar3 * 4) = iVar4 >> 0x10;
            }
          }
LAB_ram_0006f612:
          fmfsr(uVar27);
          uVar19 = 0;
          for (iVar3 = 0; iVar3 < iVar15; iVar3 = iVar3 + 1) {
            iVar4 = *(int *)(iVar5 + iVar3 * 4);
            uVar19 = uVar19 + (iVar4 * iVar4 >> 8);
          }
          if (uVar19 != 0) {
            for (; (uVar19 & 0x80000000) == 0; uVar19 = uVar19 << 1 | 1) {
            }
            fmfsr(uVar23);
            fmfsr(uVar24);
                    /* WARNING: Bad instruction - Truncating control flow here */
            halt_baddata();
          }
        }
        uVar12 = uVar12 + 1;
        iVar5 = iVar5 + iVar15 * 4;
        if (uVar12 == 8) {
          uVar9 = (uint)*pbVar11;
          uVar12 = 0;
          pbVar11 = pbVar11 + 1;
          psVar21 = psVar21 + 1;
        }
        else {
          uVar9 = uVar9 >> 1;
          psVar21 = psVar21 + 1;
        }
      }
      iVar5 = iVar5 + (iVar22 - *(short *)(puVar10 + uVar19 * 2)) * 4;
    }
    pcVar7 = pcVar7 + *(byte *)(iVar13 + 3);
    iVar8 = iVar8 + 1;
  } while( true );
}


// ===== FUN_ram_00049464 @ ram:00049464 size 32
// callers: [ram:00049572 (FUN_ram_00049542), ram:0004957a (FUN_ram_00049542), ram:00049992 (FUN_ram_00049982)]

undefined4 FUN_ram_00049464(int param_1)

{
  if (param_1 == 0x1d2000) {
    FUN_ram_000114be(1,0x1d2,1);
    return 0;
  }
  return 0xffffff0c;
}


// ===== FUN_ram_000494a0 @ ram:000494a0 size 34
// callers: [ram:000495e6 (FUN_ram_000495a4), ram:000495ee (FUN_ram_000495a4), ram:00049610 (FUN_ram_000495a4), ram:0004961a (FUN_ram_000495a4), ram:0004991e (FUN_ram_0004990e)]

undefined4 FUN_ram_000494a0(uint param_1)

{
  if ((param_1 & 0xffffefff) == 0x1d0000) {
    FUN_ram_000114be(1,param_1 >> 0xc,1);
    return 0;
  }
  return 0xffffff0c;
}


// ===== FUN_ram_000497f6 @ ram:000497f6 size 124
// callers: [ram:00043e5a (FUN_ram_00043e50)]

undefined4 FUN_ram_000497f6(undefined4 param_1,undefined4 param_2)

{
  ushort uVar1;
  uint uVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  int unaff_gp;
  
  iVar5 = *(int *)(unaff_gp + -0xcad0);
  uVar1 = *(short *)(iVar5 + 0x1e) + 1;
  *(ushort *)(iVar5 + 0x1e) = uVar1;
  if (uVar1 < 0x20) {
    iVar4 = *(int *)(iVar5 + 0x18) + 0x80;
    goto LAB_ram_00049856;
  }
  uVar2 = (uint)*(byte *)(iVar5 + 0x1c);
  iVar4 = *(int *)(iVar5 + uVar2 * 0xc);
  if (iVar4 == 0x1d0000) {
    uVar3 = 1;
LAB_ram_00049832:
    *(undefined1 *)(iVar5 + 0xa2) = uVar3;
  }
  else if (iVar4 == 0x1d1000) {
    uVar3 = 2;
    goto LAB_ram_00049832;
  }
  *(bool *)(iVar5 + 0x1c) = uVar2 != 1;
  iVar4 = *(int *)(iVar5 + (uint)(uVar2 != 1) * 0xc);
  *(undefined2 *)(iVar5 + 0x1e) = 0;
LAB_ram_00049856:
  *(int *)(iVar5 + 0x18) = iVar4;
  FUN_ram_000d0b90(iVar5 + 0x22,param_1,param_2);
  *(undefined1 *)(iVar5 + 0x20) = 1;
  *(char *)(iVar5 + 0x21) = (char)param_2;
  return 0;
}


// ===== FUN_ram_0004990e @ ram:0004990e size 116
// callers: [ram:00049a42 (FUN_ram_00049a1c)]

undefined4 FUN_ram_0004990e(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int unaff_gp;
  
  if (*(char *)(param_1 + 0xa2) == '\x01') {
    uVar2 = 0x1d0000;
  }
  else {
    if (*(char *)(param_1 + 0xa2) != '\x02') goto LAB_ram_0004993e;
    uVar2 = 0x1d1000;
  }
  cVar1 = FUN_ram_000494a0(uVar2);
  if (cVar1 == '\0') {
    *(undefined1 *)(param_1 + 0xa2) = 0;
  }
  *(undefined1 *)(unaff_gp + -0x980) = 2;
LAB_ram_0004993e:
  if (*(char *)(param_1 + 0x20) == '\x01') {
    FUN_ram_0005c4fa(*(undefined4 *)(unaff_gp + -0xb8b4),0,0xffffffff,0);
    iVar3 = FUN_ram_00049484(*(undefined4 *)(param_1 + 0x18),param_1 + 0x22,
                             *(undefined1 *)(param_1 + 0x21));
    if (iVar3 == 0) {
      *(undefined1 *)(*(int *)(unaff_gp + -0xcad0) + 0x20) = 0;
      *(undefined1 *)(unaff_gp + -0x980) = 0;
    }
    FUN_ram_0005c306(*(undefined4 *)(unaff_gp + -0xb8b4),0,0,0);
  }
  return 0;
}


// ===== FUN_ram_00049982 @ ram:00049982 size 102
// callers: [ram:00049a54 (FUN_ram_00049a1c)]

undefined4 FUN_ram_00049982(int param_1)

{
  char cVar1;
  int iVar2;
  int unaff_gp;
  
  if (*(char *)(param_1 + 0x96) == '\x01') {
    cVar1 = FUN_ram_00049464(0x1d2000);
    if (cVar1 == '\0') {
      *(undefined1 *)(param_1 + 0x96) = 0;
    }
    *(undefined1 *)(unaff_gp + -0x980) = 2;
  }
  if (*(char *)(param_1 + 0x14) == '\x01') {
    FUN_ram_0005c4fa(*(undefined4 *)(unaff_gp + -0xb8b4),0,0xffffffff,0);
    iVar2 = FUN_ram_00049446(*(undefined4 *)(param_1 + 0xc),param_1 + 0x16,
                             *(undefined1 *)(param_1 + 0x15));
    if (iVar2 == 0) {
      *(undefined1 *)(*(int *)(unaff_gp + -0xcac8) + 0x14) = 0;
      *(undefined1 *)(unaff_gp + -0x980) = 0;
    }
    FUN_ram_0005c306(*(undefined4 *)(unaff_gp + -0xb8b4),0,0,0);
  }
  return 0;
}


