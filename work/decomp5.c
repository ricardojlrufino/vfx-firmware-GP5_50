// ===== FUN_ram_000453d0 @ ram:000453d0 size 394
// callers: [ram:000475de (FUN_ram_000475d8)]

undefined4 FUN_ram_000453d0(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int unaff_gp;
  undefined4 in_fs0;
  
  if (((9 < param_1) || (uVar1 = FUN_ram_00043996(), uVar1 <= param_2)) ||
     (iVar7 = unaff_gp + -0x1010, *(byte *)(iVar7 + param_1 + 0x2b6) == param_2)) {
    return 0;
  }
  FUN_ram_00045396(param_1,param_2);
  if (((*(char *)(unaff_gp + -0xfcf) != '\0') && (param_1 == 3)) &&
     (iVar2 = FUN_ram_00019c5c(*(undefined4 *)(unaff_gp + -0xf75)), iVar2 < 0x15)) {
    FUN_ram_000197ac(3,param_2);
    uVar3 = FUN_ram_00019c5c();
    *(char *)(unaff_gp + -0xd56) = (char)uVar3;
    uVar4 = FUN_ram_000199e2();
    *(undefined4 *)(unaff_gp + -0xf75) = uVar4;
    iVar2 = FUN_ram_000197bc(4,0);
    for (uVar1 = 0; (int)uVar1 < (int)(iVar2 * (uint)(iVar2 < 8) | (uint)(7 < iVar2) * 8);
        uVar1 = uVar1 + 1) {
      iVar5 = FUN_ram_000198a2(4,*(undefined1 *)(unaff_gp + -0xd56),uVar1);
      FUN_ram_00019c2e(uVar3,uVar1 & 0xff);
      uVar4 = fmfsr(in_fs0);
      *(undefined4 *)(iVar7 + iVar5 * 4 + 0x133) = uVar4;
    }
    FUN_ram_000466fe(4,uVar3);
    FUN_ram_0004305e(2,4,uVar3);
  }
  iVar2 = FUN_ram_00043a32(param_1,param_2);
  if (9 < iVar2) {
    iVar2 = 8;
  }
  if (param_1 == 4) {
    for (uVar1 = 0; (int)uVar1 < iVar2; uVar1 = uVar1 + 1) {
      iVar5 = FUN_ram_00043a62(4,uVar1);
      FUN_ram_00019c2e(param_2,uVar1 & 0xff);
      uVar3 = fmfsr(in_fs0);
      *(undefined4 *)(iVar7 + iVar5 * 4 + 0x133) = uVar3;
    }
  }
  else if (param_1 == 9) {
    for (uVar1 = 0; (int)uVar1 < iVar2; uVar1 = uVar1 + 1) {
      iVar5 = FUN_ram_00043a62(9,uVar1);
      FUN_ram_00019fe6(param_2,uVar1 & 0xff);
      uVar3 = fmfsr(in_fs0);
      *(undefined4 *)(iVar7 + iVar5 * 4 + 0x1d3) = uVar3;
    }
    goto LAB_ram_00045512;
  }
  for (iVar5 = 0; iVar5 < iVar2; iVar5 = iVar5 + 1) {
    iVar6 = FUN_ram_00043a62(param_1,iVar5);
    FUN_ram_000198f2(param_1,param_2,iVar5);
    uVar3 = fmfsr(in_fs0);
    *(undefined4 *)(iVar7 + (iVar6 + param_1 * 8) * 4 + 0xb3) = uVar3;
  }
LAB_ram_00045512:
  if ((int)*(char *)(unaff_gp + -0xe09) == param_1) {
    FUN_ram_00047d68(0,0,0);
  }
  FUN_ram_00043d52(1);
  return 1;
}


// ===== FUN_ram_0004557e @ ram:0004557e size 334
// callers: [ram:000476ea (FUN_ram_000476e4), ram:00047818 (FUN_ram_0004772c)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_ram_0004557e(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int unaff_gp;
  undefined4 in_fs0;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 auStack_4c [18];
  byte local_3a;
  
  if ((9 < param_1) || (7 < param_2)) {
    return 0xffff;
  }
  uVar6 = fcpyss(in_fs0,in_fs0);
  FUN_ram_00043b2c();
  uVar8 = fcpyss(in_fs0,in_fs0);
  FUN_ram_00043ba6(param_1,param_2);
  uVar9 = fcpyss(in_fs0,in_fs0);
  FUN_ram_00043a9e(param_1,param_2);
  uVar7 = fcpyss(in_fs0,in_fs0);
  FUN_ram_00043c20(param_1,param_2);
  uVar5 = fcmps(DAT_ram_000d3b84,uVar6,1,0);
  iVar1 = fmfsr(uVar5);
  uVar5 = fdivs(uVar6,in_fs0);
  if (iVar1 == 0) {
    uVar5 = fsubs(uVar5,DAT_ram_000d5c8c);
  }
  else {
    uVar5 = fadds(uVar5,DAT_ram_000d5c8c);
  }
  uVar5 = fs2si.z(uVar5);
  uVar5 = fsi2s(uVar5);
  uVar5 = fmuls(uVar5,in_fs0);
  uVar5 = fcmps(uVar9,uVar5,1,0);
  uVar5 = fcmovns(uVar9,uVar5);
  uVar5 = fcmps(uVar5,uVar8,1,0);
  uVar6 = fcmovns(uVar8,uVar5);
  uVar5 = fcmps(uVar6,uVar7,0,0);
  iVar1 = fmfsr(uVar5);
  if (iVar1 == 0) {
    FUN_ram_00043d52(1);
  }
  fcpyss(uVar6,uVar6);
  iVar1 = unaff_gp + -0x1010 + param_1;
  FUN_ram_00043ac0(param_1,param_2);
  FUN_ram_0001991e(param_1,*(undefined1 *)(iVar1 + 0x2b6),param_2,auStack_4c);
  if ((local_3a & 0xf0) == 0x20) {
    uVar7 = fs2si.z(uVar7);
    uVar5 = fs2si.z(uVar6);
    iVar3 = fmfsr(uVar7);
    iVar2 = fmfsr(uVar5);
    if (iVar3 != iVar2) {
      uVar4 = local_3a & 0xf;
      uVar5 = fcmps(DAT_ram_000d5894,uVar6,2,0);
      iVar2 = fmfsr(uVar5);
      if (iVar2 == 0) {
        if ((param_1 == 4) || (param_1 == 9)) goto LAB_ram_000456ac;
        FUN_ram_000198f2(param_1,*(undefined1 *)(iVar1 + 0x2b6),uVar4);
      }
      FUN_ram_00043ac0(param_1,uVar4);
      goto LAB_ram_000456ac;
    }
  }
  uVar4 = 0xffff;
LAB_ram_000456ac:
  if (param_3 != 0) {
    FUN_ram_00043d52(1);
  }
  return uVar4;
}


// ===== FUN_ram_00045950 @ ram:00045950 size 8
// callers: [ram:000463b6 (FUN_ram_00046366), ram:000466d2 (FUN_ram_000466ac), ram:00046724 (FUN_ram_000466fe)]

void FUN_ram_00045950(void)

{
  FUN_ram_00019774();
  return;
}


// ===== FUN_ram_000439b6 @ ram:000439b6 size 38
// callers: [ram:000453b0 (FUN_ram_00045396), ram:00046bee (FUN_ram_00046bec)]

undefined4 FUN_ram_000439b6(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  if (param_1 == 4) {
    uVar1 = FUN_ram_000199e2(param_2);
  }
  else if (param_1 == 9) {
    uVar1 = FUN_ram_00019d96(param_2);
  }
  else {
    uVar1 = FUN_ram_00019768();
  }
  return uVar1;
}


