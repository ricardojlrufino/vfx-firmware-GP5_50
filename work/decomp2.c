// ===== FUN_ram_000196a8 @ ram:000196a8 size 48
// callers: [ram:000196e0 (FUN_ram_000196d8)]

undefined4 FUN_ram_000196a8(void)

{
  int iVar1;
  int iVar2;
  int unaff_gp;
  
  iVar1 = FUN_ram_0005cfc8(0x3c);
  *(int *)(unaff_gp + -0xc8c4) = iVar1;
  if (iVar1 != 0) {
    iVar1 = 0;
    while( true ) {
      iVar2 = FUN_ram_0005cfc8(8);
      *(int *)(unaff_gp + -0x35fc + iVar1 * 4) = iVar2;
      if (iVar2 == 0) break;
      iVar1 = iVar1 + 1;
      if (iVar1 == 10) {
        return 1;
      }
    }
  }
  return 0;
}


// ===== FUN_ram_00019768 @ ram:00019768 size 12
// callers: [ram:000439d2 (FUN_ram_000439b6)]

undefined4 FUN_ram_00019768(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)FUN_ram_0001966a();
  uVar2 = 0;
  if (puVar1 != (undefined4 *)0x0) {
    uVar2 = *puVar1;
  }
  return uVar2;
}


// ===== FUN_ram_00019774 @ ram:00019774 size 14
// callers: [ram:00045952 (FUN_ram_00045950)]

undefined1 FUN_ram_00019774(void)

{
  undefined1 uVar1;
  int iVar2;
  
  iVar2 = FUN_ram_0001966a();
  uVar1 = 0;
  if (iVar2 != 0) {
    uVar1 = *(undefined1 *)(iVar2 + 9);
  }
  return uVar1;
}


// ===== FUN_ram_00019782 @ ram:00019782 size 42
// callers: [ram:000439f8 (FUN_ram_000439dc)]

int FUN_ram_00019782(undefined4 param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = FUN_ram_00019746();
  iVar3 = 0;
  while( true ) {
    if (iVar1 <= iVar3) {
      return 0;
    }
    piVar2 = (int *)FUN_ram_0001966a(param_1,iVar3);
    if (*piVar2 == param_2) break;
    iVar3 = iVar3 + 1;
  }
  return iVar3;
}


// ===== FUN_ram_000197ac @ ram:000197ac size 16
// callers: [ram:0004542c (FUN_ram_000453d0)]

undefined4 FUN_ram_000197ac(void)

{
  int iVar1;
  
  iVar1 = FUN_ram_0001966a();
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return *(undefined4 *)(iVar1 + 4);
}


// ===== FUN_ram_000197bc @ ram:000197bc size 14
// callers: [ram:000197e0 (FUN_ram_000197ca), ram:0001984e (FUN_ram_0001982e), ram:00043a3e (FUN_ram_00043a32), ram:0004544a (FUN_ram_000453d0)]

undefined1 FUN_ram_000197bc(void)

{
  undefined1 uVar1;
  int iVar2;
  
  iVar2 = FUN_ram_0001966a();
  uVar1 = 0;
  if (iVar2 != 0) {
    uVar1 = *(undefined1 *)(iVar2 + 8);
  }
  return uVar1;
}


// ===== FUN_ram_000198a2 @ ram:000198a2 size 34
// callers: [ram:00043a76 (FUN_ram_00043a62), ram:00045464 (FUN_ram_000453d0)]

undefined1 FUN_ram_000198a2(undefined4 param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = FUN_ram_0001966a();
  if ((iVar1 == 0) || (*(byte *)(iVar1 + 8) <= param_3)) {
    return 0;
  }
  return *(undefined1 *)(iVar1 + param_3 * 0x18 + 0x24);
}


// ===== FUN_ram_000198c4 @ ram:000198c4 size 46
// callers: [ram:00043a94 (FUN_ram_00043a80)]

int FUN_ram_000198c4(undefined4 param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_ram_0001966a();
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = 0;
    while( true ) {
      if ((int)(uint)*(byte *)(iVar1 + 8) <= iVar2) {
        return 0;
      }
      if (*(byte *)(iVar1 + iVar2 * 0x18 + 0x24) == param_3) break;
      iVar2 = iVar2 + 1;
    }
  }
  return iVar2;
}


// ===== FUN_ram_000198f2 @ ram:000198f2 size 44
// callers: [ram:00045536 (FUN_ram_000453d0), ram:0004569c (FUN_ram_0004557e)]

void FUN_ram_000198f2(undefined4 param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = FUN_ram_0001966a();
  if ((iVar1 == 0) || (*(byte *)(iVar1 + 8) <= param_3)) {
    return;
  }
  return;
}


// ===== FUN_ram_0001991e @ ram:0001991e size 76
// callers: [ram:00043b56 (FUN_ram_00043b2c), ram:00043bd0 (FUN_ram_00043ba6), ram:00043c4a (FUN_ram_00043c20), ram:00043cd2 (FUN_ram_00043c92), ram:00045642 (FUN_ram_0004557e)]

undefined4 FUN_ram_0001991e(undefined4 param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  int iVar1;
  
  iVar1 = FUN_ram_0001966a();
  if (iVar1 == 0) {
    return 1;
  }
  iVar1 = iVar1 + param_3 * 0x18;
  *param_4 = *(undefined4 *)(iVar1 + 0x14);
  param_4[1] = *(undefined4 *)(iVar1 + 0x18);
  param_4[2] = *(undefined4 *)(iVar1 + 0x1c);
  param_4[3] = *(undefined4 *)(iVar1 + 0x20);
  *(undefined1 *)(param_4 + 4) = *(undefined1 *)(iVar1 + 0x24);
  *(undefined1 *)((int)param_4 + 0x11) = *(undefined1 *)(iVar1 + 0x25);
  *(undefined1 *)((int)param_4 + 0x12) = *(undefined1 *)(iVar1 + 0x26);
  *(undefined1 *)((int)param_4 + 0x13) = *(undefined1 *)(iVar1 + 0x27);
  return 0;
}


// ===== FUN_ram_00043a02 @ ram:00043a02 size 48
// callers: [ram:00043af6 (FUN_ram_00043ae2)]

undefined4 FUN_ram_00043a02(int param_1,undefined1 param_2,undefined4 param_3,undefined1 param_4)

{
  undefined4 uVar1;
  
  if (param_1 == 4) {
    uVar1 = FUN_ram_000199b0(param_2,param_3,param_4);
  }
  else if (param_1 == 9) {
    uVar1 = FUN_ram_00019d62(param_2,param_3,param_4);
  }
  else {
    uVar1 = FUN_ram_000197ca();
  }
  return uVar1;
}


// ===== FUN_ram_00043a44 @ ram:00043a44 size 30
// callers: [ram:00043b26 (FUN_ram_00043b0e)]

void FUN_ram_00043a44(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                     undefined4 param_5)

{
  if ((param_1 == 4) || (param_1 == 9)) {
    param_2 = 0;
  }
  FUN_ram_0001982e(param_1,param_2,param_3,param_4,param_5);
  return;
}


