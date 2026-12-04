// ===== FUN_ram_0001786c @ ram:0001786c size 64
// callers: [ram:00049228 (FUN_ram_000491fe)]

void FUN_ram_0001786c(uint *param_1)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  int unaff_gp;
  
  *(undefined4 *)(unaff_gp + -0xcb70) = 0;
  *(undefined4 *)(unaff_gp + -0xcb74) = 0;
  *(undefined2 *)(unaff_gp + -0xcbcc) = 0;
  *(undefined2 *)(unaff_gp + -0xcbc6) = 0;
  *(undefined4 *)(unaff_gp + -0xcb78) = 0;
  uVar1 = *param_1;
  *(undefined2 *)(unaff_gp + -0xcbca) = 0xffff;
  *(undefined2 *)(unaff_gp + -0xcbc8) = 0xffff;
  if (10 < uVar1) {
    uVar1 = 10;
  }
  puVar2 = param_1;
  for (uVar3 = 0; puVar2 = puVar2 + 1, uVar3 != uVar1; uVar3 = uVar3 + 1) {
    *(uint *)(unaff_gp + -0x3f04 + uVar3 * 4) = *puVar2 + (int)param_1;
  }
  return;
}


// ===== FUN_ram_00017a16 @ ram:00017a16 size 150
// callers: [ram:00049230 (FUN_ram_000491fe)]

void FUN_ram_00017a16(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int unaff_gp;
  
  *(undefined2 *)(unaff_gp + -0xcbc4) = 0;
  *(undefined2 *)(unaff_gp + -0xcbc2) = 0;
  FUN_ram_000d0c6c(unaff_gp + -0x3e64,0,0x800);
  FUN_ram_000d0c6c(unaff_gp + -0x3edc,0,0x20);
  FUN_ram_000d0c6c(unaff_gp + -0x3e84,0,0x20);
  FUN_ram_000d0c6c(unaff_gp + -0x3664,0,0x40);
  uVar1 = *param_1;
  uVar3 = uVar1;
  if (4 < uVar1) {
    uVar3 = 4;
  }
  for (uVar2 = 0; uVar2 < uVar3; uVar2 = uVar2 + 1 & 0xffff) {
    *(uint *)(unaff_gp + -0x3e9c + (uVar2 + 2) * 4) = param_1[uVar2 + 1] + (int)param_1;
  }
  for (uVar2 = 0; uVar2 < uVar3; uVar2 = uVar2 + 1 & 0xffff) {
    *(short *)(unaff_gp + -0x3e9c + uVar2 * 2) =
         (short)((int)((param_1[uVar1 + uVar2 + 1] & 0xffff) * 0x2c) >> 6);
  }
  return;
}


// ===== FUN_ram_0004933e @ ram:0004933e size 68
// callers: [ram:0004942a (FUN_ram_00049414)]

void FUN_ram_0004933e(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int unaff_gp;
  
  FUN_ram_000491fe();
  do {
    do {
      FUN_ram_0005cb88(1);
      uVar1 = FUN_ram_00049328();
    } while (uVar1 < 0x80);
    FUN_ram_00049236(*(undefined4 *)(*(int *)(unaff_gp + -0xcad4) + 0x20));
    iVar2 = *(int *)(*(int *)(unaff_gp + -0xcad4) + 0x1c);
    iVar4 = *(int *)(*(int *)(unaff_gp + -0xcad4) + 0x20);
    iVar3 = 0;
    do {
      *(short *)(iVar2 + iVar3 * 2) = (short)((uint)*(undefined4 *)(iVar4 + iVar3 * 4) >> 8);
      iVar3 = iVar3 + 1;
    } while (iVar3 != 0x40);
    FUN_ram_00049312();
  } while( true );
}


// ===== FUN_ram_000114be @ ram:000114be size 394
// callers: [ram:00049476 (FUN_ram_00049464), ram:000494b4 (FUN_ram_000494a0), ram:000496f6 (FUN_ram_000496de), ram:0004970e (FUN_ram_00049704), ram:00051968 (FUN_ram_00051924), ram:000552f8 (FUN_ram_00055290), ram:0005539e (FUN_ram_0005530c), ram:000554f8 (FUN_ram_000554a2), ram:00055580 (FUN_ram_000554a2), ram:0005a17e (FUN_ram_0005a098), ram:0005a2f8 (FUN_ram_0005a2ee), ram:0005a320 (FUN_ram_0005a30a), ram:0005a32c (FUN_ram_0005a30a), ram:0005a338 (FUN_ram_0005a30a), ram:0005a3a0 (FUN_ram_0005a382), ram:0005a460 (FUN_ram_0005a3da), ram:0005a522 (FUN_ram_0005a4a8), ram:0005a52e (FUN_ram_0005a4a8)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_ram_000114be(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int unaff_gp;
  
  if (param_1 == 1) {
    if (*(uint *)(unaff_gp + 0x9c98) < (uint)((param_2 + 1) * 0x1000)) {
      return;
    }
  }
  else if ((param_1 == 2) && (*(uint *)(unaff_gp + 0x9c98) < (uint)((param_2 + 1) * 0x10000))) {
    return;
  }
  setgie(0);
  dsb();
  dsb();
  if ((_DAT_ram_40007054 & 1) != 0) {
    FUN_ram_0001054e();
  }
  if (param_1 == 1) {
    param_2 = param_2 << 0xc;
    uVar2 = 0x300;
    iVar1 = 0x17;
    uVar3 = 0x20;
  }
  else if (param_1 == 0) {
    uVar2 = 0x700;
    iVar1 = 0;
    param_2 = 0;
    uVar3 = 199;
  }
  else {
    if (param_1 != 2) {
      return;
    }
    param_2 = param_2 << 0x10;
    uVar2 = 0x300;
    iVar1 = 0x17;
    uVar3 = 0xd8;
  }
  if (iVar1 != 0) {
    _DAT_ram_40007014 = param_2;
  }
  FUN_ram_000101f6(6,7,0,0x700,0);
  FUN_ram_000101f6(uVar3,7,iVar1,uVar2,0);
  do {
  } while (_DAT_ram_4000702c != 0);
  if ((param_3 == 0) || (param_1 == 0)) {
    while (iVar1 = FUN_ram_0001089a(), iVar1 != 0) {
      FUN_ram_00010124(100);
    }
    _DAT_ram_40007008 = _DAT_ram_40007008 & 0xfffffff7;
    setgie(1);
    dsb();
  }
  else {
    if (*(char *)(unaff_gp + 0x9c90) == -0x11) {
      FUN_ram_00010124(100);
    }
    else if (*(char *)(unaff_gp + 0x9c90) == ' ') {
      FUN_ram_00010108();
      FUN_ram_00010124();
    }
    else {
      FUN_ram_00010124(200);
    }
    FUN_ram_000105be();
    FUN_ram_00010124(0x1e);
    *(undefined4 *)(unaff_gp + -0xb308) = 1;
    setgie(1);
    dsb();
    do {
      iVar1 = FUN_ram_000110e2();
    } while (iVar1 == 0);
    *(undefined4 *)(unaff_gp + -0xb308) = 0;
  }
  return;
}


// ===== FUN_ram_00049484 @ ram:00049484 size 28
// callers: [ram:0004995e (FUN_ram_0004990e)]

undefined1 FUN_ram_00049484(int param_1)

{
  undefined1 uVar1;
  
  if (param_1 - 0x1d0000U < 0x2001) {
    uVar1 = FUN_ram_00011160();
    return uVar1;
  }
  return 0;
}


// ===== FUN_ram_00049446 @ ram:00049446 size 30
// callers: [ram:000499c4 (FUN_ram_00049982)]

undefined1 FUN_ram_00049446(int param_1)

{
  undefined1 uVar1;
  
  if (param_1 - 0x1d2000U < 0xd001) {
    uVar1 = FUN_ram_00011160();
    return uVar1;
  }
  return 0;
}


