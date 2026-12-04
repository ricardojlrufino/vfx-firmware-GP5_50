// ===== FUN_ram_0004972e @ ram:0004972e size 34
// callers: [ram:00041ef4 (FUN_ram_00041edc), ram:00042a40 (FUN_ram_00042a26), ram:00043fbc (FUN_ram_00043fa6), ram:00043fe4 (FUN_ram_00043fa6)]

void FUN_ram_0004972e(undefined4 param_1,int param_2,undefined4 param_3)

{
  FUN_ram_0005cb88(1);
  FUN_ram_00010f9e((param_2 + 0x5dc) * 0x400,param_1,param_3,10);
  return;
}


// ===== FUN_ram_000497de @ ram:000497de size 24
// callers: [ram:00043f5a (FUN_ram_00043f50)]

void FUN_ram_000497de(undefined4 param_1,undefined4 param_2)

{
  int unaff_gp;
  
  FUN_ram_00010f9e(*(undefined4 *)(*(int *)(unaff_gp + -0xcad0) + 0x18),param_1,param_2,10);
  return;
}


// ===== FUN_ram_000494fc @ ram:000494fc size 70
// callers: [ram:0004954c (FUN_ram_00049542), ram:000495ae (FUN_ram_000495a4), ram:000495ba (FUN_ram_000495a4)]

int FUN_ram_000494fc(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short local_32;
  
  iVar2 = 0x1000 / param_2 - 1;
  iVar1 = iVar2 * param_2;
  local_32 = -1;
  iVar3 = 0;
  while( true ) {
    if (iVar2 == -1) {
      return -1;
    }
    FUN_ram_00010f9e(iVar3 + param_1 + iVar1,&local_32,2,10);
    iVar3 = iVar3 - param_2;
    if (local_32 == 0x5aa5) break;
    iVar2 = iVar2 + -1;
  }
  return iVar2;
}


// ===== FUN_ram_00049542 @ ram:00049542 size 98
// callers: [ram:00049b0a (FUN_ram_00049ac8)]

void FUN_ram_00049542(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_ram_000494fc(*param_1,0x80);
  if (iVar1 == -1) {
    iVar1 = FUN_ram_000494c2(*param_1,0x80,1);
    while (iVar1 != 0) {
      iVar1 = FUN_ram_00049464(*param_1);
    }
    iVar1 = FUN_ram_000494c2(*param_1,0x80,1);
    while (iVar1 != 0) {
      iVar1 = FUN_ram_00049464(*param_1);
    }
    param_1[3] = *param_1;
    *(undefined1 *)(param_1 + 4) = 0;
    iVar1 = 0;
  }
  else {
    param_1[3] = *param_1 + iVar1 * (uint)*(ushort *)((int)param_1 + 6);
    *(undefined1 *)(param_1 + 4) = 0;
  }
  *(short *)((int)param_1 + 0x12) = (short)iVar1;
  return;
}


// ===== FUN_ram_000495a4 @ ram:000495a4 size 182
// callers: [ram:00049b02 (FUN_ram_00049ac8)]

void FUN_ram_000495a4(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_ram_000494fc(*param_1,0x80);
  iVar2 = FUN_ram_000494fc(param_1[3],0x80);
  if (iVar1 == -1) {
    if (iVar2 == -1) {
      iVar1 = FUN_ram_000494c2(*param_1,0x80,1);
      while (iVar1 != 0) {
        iVar1 = FUN_ram_000494a0(*param_1);
      }
      iVar1 = FUN_ram_000494c2(param_1[3],0x80,1);
      while (iVar1 != 0) {
        iVar1 = FUN_ram_000494a0(param_1[3]);
      }
      param_1[6] = *param_1;
      *(undefined1 *)(param_1 + 7) = 0;
      *(undefined2 *)((int)param_1 + 0x1e) = 0;
      return;
    }
LAB_ram_00049642:
    param_1[6] = param_1[3] + iVar2 * (uint)*(ushort *)((int)param_1 + 0x12);
    *(undefined1 *)(param_1 + 7) = 1;
    *(short *)((int)param_1 + 0x1e) = (short)iVar2;
    return;
  }
  if (iVar2 == -1) {
    param_1[6] = *param_1 + iVar1 * (uint)*(ushort *)((int)param_1 + 6);
  }
  else {
    if (iVar2 < iVar1) {
      do {
        iVar1 = FUN_ram_000494a0(*param_1);
      } while (iVar1 != 0);
      goto LAB_ram_00049642;
    }
    do {
      iVar2 = FUN_ram_000494a0(param_1[3]);
    } while (iVar2 != 0);
    param_1[6] = *param_1 + iVar1 * (uint)*(ushort *)((int)param_1 + 6);
  }
  *(undefined1 *)(param_1 + 7) = 0;
  *(short *)((int)param_1 + 0x1e) = (short)iVar1;
  return;
}


// ===== FUN_ram_00049704 @ ram:00049704 size 18
// callers: [ram:000499f8 (FUN_ram_000499e8)]

undefined4 FUN_ram_00049704(void)

{
  FUN_ram_000114be(1,0x176,1);
  return 0;
}


// ===== FUN_ram_000496de @ ram:000496de size 38
// callers: [ram:000498ce (FUN_ram_000498a6)]

undefined4 FUN_ram_000496de(uint param_1)

{
  if (param_1 - 0x177000 < 0x19000) {
    FUN_ram_000114be(1,param_1 >> 0xc,1);
    return 0;
  }
  return 0xffffff0c;
}


// ===== FUN_ram_00011160 @ ram:00011160 size 732
// callers: [ram:00049458 (FUN_ram_00049446), ram:00049494 (FUN_ram_00049484), ram:000496ca (FUN_ram_000496b4), ram:00049726 (FUN_ram_00049716), ram:000519be (FUN_ram_00051924), ram:000553b4 (FUN_ram_0005530c), ram:0005a15c (FUN_ram_0005a098), ram:0005a212 (FUN_ram_0005a190), ram:0005a3b0 (FUN_ram_0005a382), ram:0005a470 (FUN_ram_0005a3da), ram:0005a560 (FUN_ram_0005a4a8), ram:0005a5aa (FUN_ram_0005a4a8), ram:0005a63e (FUN_ram_0005a4a8)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_ram_00011160(uint param_1,undefined4 *param_2,uint param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int unaff_gp;
  
  if (*(uint *)(unaff_gp + 0x9c98) < param_1 + param_3) {
    uVar7 = 0xffffff0c;
  }
  else {
    setgie(0);
    dsb();
    dsb();
    if ((_DAT_ram_40007054 & 1) != 0) {
      FUN_ram_0001054e();
    }
    uVar1 = param_1 & 0xff;
    uVar5 = param_3 + uVar1;
    uVar6 = -uVar1 & 3;
    if (uVar5 < 0x100) {
      iVar3 = param_3 - 1;
      uVar5 = 0;
      uVar4 = 1;
    }
    else {
      uVar4 = uVar5 >> 8;
      iVar3 = 0xff - uVar1;
      uVar5 = uVar5 & 0xff;
      param_3 = 0x100 - uVar1;
    }
    if (*(int *)(unaff_gp + 0x9c93) == 2) {
      if (*(char *)(unaff_gp + 0x9c97) == '\0') {
        uVar8 = 0x340;
        uVar7 = 2;
      }
      else {
        uVar8 = 0x343;
        uVar7 = 0x32;
      }
    }
    else {
      uVar8 = 0x340;
      uVar7 = 2;
    }
    while (uVar4 != 0) {
      FUN_ram_000101f6(6,7,0,0x700,0);
      _DAT_ram_40007004 = *param_2;
      param_2 = param_2 + 1;
      iVar2 = param_3 - 4;
      _DAT_ram_40007014 = param_1;
      FUN_ram_000101f6(uVar7,7,0x17,uVar8,iVar3);
      while( true ) {
        do {
        } while ((_DAT_ram_40007024 >> 3 & 1) != 0);
        if (iVar2 < 4) break;
        _DAT_ram_40007004 = *param_2;
        _DAT_ram_40030000 = 0;
        param_2 = param_2 + 1;
        iVar2 = iVar2 + -4;
      }
      if (iVar2 < 1) {
        if (iVar2 != 0) {
          param_2 = (undefined4 *)((int)param_2 + (uVar6 - 4));
        }
      }
      else {
        _DAT_ram_40007004 = *param_2;
        _DAT_ram_40030000 = 0;
        param_2 = (undefined4 *)((int)param_2 + uVar6);
      }
      do {
      } while (_DAT_ram_4000702c != 0);
      if (param_4 == 1) {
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
          iVar2 = FUN_ram_000110e2();
        } while (iVar2 == 0);
        setgie(0);
        dsb();
        dsb();
        *(undefined4 *)(unaff_gp + -0xb308) = 0;
        if ((_DAT_ram_40007054 & 1) != 0) {
          FUN_ram_0001054e();
        }
      }
      else {
        while (iVar2 = FUN_ram_0001089a(), iVar2 != 0) {
          FUN_ram_00010124(100);
        }
        _DAT_ram_40007008 = _DAT_ram_40007008 & 0xfffffff7;
      }
      param_1 = param_1 + iVar3 + 1;
      uVar4 = uVar4 - 1;
      if (uVar4 == 0) {
        if (uVar5 == 0) {
          if ((*(int *)(unaff_gp + 0x9c93) == 2) && (*(char *)(unaff_gp + 0x9c90) == '\x1c')) {
            if ((_DAT_ram_40007054 & 1) != 0) {
              FUN_ram_000101f6(0xff,1,0,0x30,0);
            }
            FUN_ram_000101f6(0xff,1,0,0x30,0);
            *(undefined1 *)(unaff_gp + 0x9c97) = 1;
          }
          break;
        }
        uVar6 = uVar5 & 3;
        iVar3 = uVar5 - 1;
        uVar4 = 1;
        param_3 = uVar5;
        uVar5 = 0;
      }
      else {
        iVar3 = 0xff;
        param_3 = 0x100;
      }
    }
    setgie(1);
    dsb();
    do {
    } while ((_DAT_ram_4000702c & 1) != 0);
    uVar7 = 0;
  }
  return uVar7;
}


