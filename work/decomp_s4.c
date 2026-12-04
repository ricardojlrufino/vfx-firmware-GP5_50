// ===== FUN_ram_0002bcea @ ram:0002bcea size 316
// callers: [ram:0002bee6 (FUN_ram_0002be26), ram:0002c1fe (FUN_ram_0002bf52), ram:0002c9b2 (FUN_ram_0002c980), ram:0002ca00 (FUN_ram_0002c980)]

void FUN_ram_0002bcea(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uStack_6c;
  undefined4 uStack_64;
  code *pcStack_60;
  code *pcStack_58;
  code *pcStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  uint uStack_38;
  
  uStack_64 = param_1;
  if (param_2 == 0) {
    if (param_3 == 0) {
      return;
    }
    if (param_4 == 1) {
      uStack_6c = FUN_ram_0002da0e();
      FUN_ram_0003a148(&uStack_64);
      pcStack_58 = FUN_ram_0002b924;
LAB_ram_0002bd50:
      iVar1 = FUN_ram_00039e76(uStack_6c);
      uStack_38 = FUN_ram_0003a28c((iVar1 << 1) >> 2,0,param_3);
      if (uStack_38 < 200) {
        uStack_38 = 200;
      }
      else if (400 < uStack_38) {
        uStack_38 = 400;
      }
      iStack_3c = FUN_ram_0002b9fa(param_1);
      iStack_44 = -iStack_3c;
      iStack_3c = param_3 - iStack_3c;
      pcStack_60 = FUN_ram_0002bcba;
      pcStack_48 = FUN_ram_0003a2a2;
      iStack_40 = iStack_44;
      iVar1 = FUN_ram_00028606(param_1,9,&uStack_64);
      if (iVar1 == 1) {
        FUN_ram_0003a1d8(&uStack_64);
        return;
      }
      return;
    }
  }
  else if (param_4 == 1) {
    uStack_6c = FUN_ram_0002da0e();
    FUN_ram_0003a148(&uStack_64);
    pcStack_58 = FUN_ram_0002b924;
    iVar1 = FUN_ram_00039e52(uStack_6c);
    uStack_38 = FUN_ram_0003a28c((iVar1 << 1) >> 2,0,param_2);
    if (uStack_38 < 200) {
      uStack_38 = 200;
    }
    else if (400 < uStack_38) {
      uStack_38 = 400;
    }
    iStack_3c = FUN_ram_0002b9ec(param_1);
    iStack_44 = -iStack_3c;
    iStack_3c = param_2 - iStack_3c;
    pcStack_60 = FUN_ram_0002bcd2;
    pcStack_48 = FUN_ram_0003a2a2;
    iStack_40 = iStack_44;
    iVar1 = FUN_ram_00028606(param_1,9,&uStack_64);
    if (iVar1 != 1) {
      return;
    }
    FUN_ram_0003a1d8(&uStack_64);
    if (param_3 == 0) {
      return;
    }
    goto LAB_ram_0002bd50;
  }
  FUN_ram_0003a17e(param_1,FUN_ram_0002bcba);
  FUN_ram_0003a17e(param_1,FUN_ram_0002bcd2);
  iVar1 = FUN_ram_00028606(param_1,9,0);
  if ((iVar1 == 1) && (iVar1 = FUN_ram_0002bc68(param_1,param_2,param_3), iVar1 == 1)) {
    FUN_ram_00028606(param_1,10,0);
    return;
  }
  return;
}


// ===== FUN_ram_0002bcea @ ram:0002bcea size 316
// callers: [ram:0002bee6 (FUN_ram_0002be26), ram:0002c1fe (FUN_ram_0002bf52), ram:0002c9b2 (FUN_ram_0002c980), ram:0002ca00 (FUN_ram_0002c980)]

void FUN_ram_0002bcea(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uStack_6c;
  undefined4 uStack_64;
  code *pcStack_60;
  code *pcStack_58;
  code *pcStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  uint uStack_38;
  
  uStack_64 = param_1;
  if (param_2 == 0) {
    if (param_3 == 0) {
      return;
    }
    if (param_4 == 1) {
      uStack_6c = FUN_ram_0002da0e();
      FUN_ram_0003a148(&uStack_64);
      pcStack_58 = FUN_ram_0002b924;
LAB_ram_0002bd50:
      iVar1 = FUN_ram_00039e76(uStack_6c);
      uStack_38 = FUN_ram_0003a28c((iVar1 << 1) >> 2,0,param_3);
      if (uStack_38 < 200) {
        uStack_38 = 200;
      }
      else if (400 < uStack_38) {
        uStack_38 = 400;
      }
      iStack_3c = FUN_ram_0002b9fa(param_1);
      iStack_44 = -iStack_3c;
      iStack_3c = param_3 - iStack_3c;
      pcStack_60 = FUN_ram_0002bcba;
      pcStack_48 = FUN_ram_0003a2a2;
      iStack_40 = iStack_44;
      iVar1 = FUN_ram_00028606(param_1,9,&uStack_64);
      if (iVar1 == 1) {
        FUN_ram_0003a1d8(&uStack_64);
        return;
      }
      return;
    }
  }
  else if (param_4 == 1) {
    uStack_6c = FUN_ram_0002da0e();
    FUN_ram_0003a148(&uStack_64);
    pcStack_58 = FUN_ram_0002b924;
    iVar1 = FUN_ram_00039e52(uStack_6c);
    uStack_38 = FUN_ram_0003a28c((iVar1 << 1) >> 2,0,param_2);
    if (uStack_38 < 200) {
      uStack_38 = 200;
    }
    else if (400 < uStack_38) {
      uStack_38 = 400;
    }
    iStack_3c = FUN_ram_0002b9ec(param_1);
    iStack_44 = -iStack_3c;
    iStack_3c = param_2 - iStack_3c;
    pcStack_60 = FUN_ram_0002bcd2;
    pcStack_48 = FUN_ram_0003a2a2;
    iStack_40 = iStack_44;
    iVar1 = FUN_ram_00028606(param_1,9,&uStack_64);
    if (iVar1 != 1) {
      return;
    }
    FUN_ram_0003a1d8(&uStack_64);
    if (param_3 == 0) {
      return;
    }
    goto LAB_ram_0002bd50;
  }
  FUN_ram_0003a17e(param_1,FUN_ram_0002bcba);
  FUN_ram_0003a17e(param_1,FUN_ram_0002bcd2);
  iVar1 = FUN_ram_00028606(param_1,9,0);
  if ((iVar1 == 1) && (iVar1 = FUN_ram_0002bc68(param_1,param_2,param_3), iVar1 == 1)) {
    FUN_ram_00028606(param_1,10,0);
    return;
  }
  return;
}


// ===== FUN_ram_00043f50 @ ram:00043f50 size 86
// callers: [ram:00044ea8 (FUN_ram_00044e92)]

void FUN_ram_00043f50(void)

{
  int iVar1;
  int unaff_gp;
  
  iVar1 = FUN_ram_000497de(unaff_gp + -0x1010,0x65);
  if ((iVar1 != 0) || (*(short *)(unaff_gp + -0x1010) != 0x5aa5)) {
    FUN_ram_00043e60();
    iVar1 = 0;
    do {
      *(char *)(unaff_gp + iVar1 + -0xdc1) = (char)iVar1;
      iVar1 = iVar1 + 1;
    } while (iVar1 != 100);
    FUN_ram_00043d5e();
    FUN_ram_00043e50();
  }
  FUN_ram_00045e9c(unaff_gp + -0x1010,*(undefined2 *)(unaff_gp + -0x100e));
  return;
}


// ===== FUN_ram_00043fa6 @ ram:00043fa6 size 844
// callers: [ram:0004256e (FUN_ram_00042532), ram:00044ec4 (FUN_ram_00044e92), ram:000450ae (FUN_ram_0004509a), ram:0004512e (FUN_ram_00045102), ram:000451ce (FUN_ram_000451c4)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_ram_00043fa6(uint param_1,short *param_2)

{
  int iVar1;
  int unaff_gp;
  
  iVar1 = FUN_ram_0004972e(param_2,*(undefined1 *)(unaff_gp + param_1 + -0xdc1),0x1aa);
  if ((iVar1 != 0) || (*param_2 != 0x5aa5)) {
    if ((int)(param_1 + 100) < 200) {
      FUN_ram_0004972e(param_2,param_1 + 100 & 0xff);
    }
    else {
      FUN_ram_000d0c6c(param_2,0,0x1aa);
      *(undefined1 *)param_2 = 0xa5;
      *(undefined1 *)((int)param_2 + 1) = 0x5a;
      *(undefined1 *)(param_2 + 2) = 0xff;
      *(undefined1 *)((int)param_2 + 5) = 0xff;
      *(undefined1 *)(param_2 + 1) = 1;
      *(undefined1 *)(param_2 + 3) = 0xaa;
      *(undefined1 *)((int)param_2 + 7) = 1;
      *(undefined1 *)((int)param_2 + 3) = 0;
      *(undefined4 *)(param_2 + 5) = DAT_ram_00140df8;
      *(undefined1 *)(param_2 + 7) = DAT_ram_00140dfc;
      *(undefined1 *)((int)param_2 + 0xf) = DAT_ram_00140dfd;
      FUN_ram_000d0c6c(param_2 + 8,0,5);
      *(undefined1 *)((int)param_2 + 0x15) = 0x32;
      *(undefined1 *)(param_2 + 0xb) = 0x78;
      *(undefined1 *)((int)param_2 + 0x1d) = 1;
      *(undefined1 *)(param_2 + 0xf) = 2;
      *(undefined1 *)((int)param_2 + 0x1f) = 9;
      *(undefined1 *)(param_2 + 0x10) = 3;
      *(undefined1 *)((int)param_2 + 0x21) = 4;
      *(undefined1 *)((int)param_2 + 0x23) = 6;
      *(undefined1 *)(param_2 + 0x12) = 7;
      *(undefined1 *)((int)param_2 + 0x25) = 8;
      *(undefined1 *)((int)param_2 + 0x17) = 0;
      *(undefined1 *)(param_2 + 0x11) = 5;
      param_2[0x13] = 0x1b;
      param_2[0x14] = 0;
      param_2[0x17] = 0;
      param_2[0x18] = 0x300;
      param_2[0x19] = 1;
      param_2[0x1a] = 0x700;
      param_2[0x1b] = 1;
      param_2[0x1c] = 0xa00;
      param_2[0x1d] = 0x35;
      param_2[0x1e] = 0x100;
      param_2[0x1f] = 0;
      param_2[0x20] = 0x400;
      param_2[0x21] = 0;
      param_2[0x22] = 0xb00;
      param_2[0x23] = 0xb;
      param_2[0x24] = 0xc00;
      param_2[0x25] = 0;
      param_2[0x26] = 0xf00;
      *(undefined4 *)(param_2 + 0x27) = DAT_ram_000d4ed8;
      *(undefined4 *)(param_2 + 0x37) = DAT_ram_000d4ed8;
      *(undefined4 *)(param_2 + 0x39) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0x47) = DAT_ram_00140a50;
      *(undefined4 *)(param_2 + 0x49) = DAT_ram_00140a54;
      *(undefined4 *)(param_2 + 0x4b) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0x57) = DAT_ram_00140a58;
      *(undefined4 *)(param_2 + 0x59) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0x5b) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0x67) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0x81) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0x87) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0x89) = DAT_ram_000d5c8c;
      *(undefined4 *)(param_2 + 0x8b) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0x97) = DAT_ram_000d4ed8;
      *(undefined4 *)(param_2 + 0x99) = _DAT_ram_00140a5c;
      *(undefined4 *)(param_2 + 0x9b) = DAT_ram_00140a58;
      *(undefined4 *)(param_2 + 0xa7) = DAT_ram_00140a58;
      *(undefined4 *)(param_2 + 0xab) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0xb7) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0xb9) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0xbb) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0xbd) = DAT_ram_000d5898;
      *(undefined4 *)(param_2 + 0xbf) = DAT_ram_000d5898;
      *(undefined1 *)(param_2 + 199) = 5;
      *(undefined1 *)((int)param_2 + 399) = 5;
      *(undefined1 *)((int)param_2 + 0x1a1) = 100;
      *(undefined1 *)(param_2 + 0xd1) = 10;
      *(undefined1 *)((int)param_2 + 0x1a5) = 100;
    }
    *(char *)(param_2 + 4) = (char)(param_1 & 0xffff);
    *(char *)((int)param_2 + 9) = (char)((param_1 & 0xffff) >> 8);
  }
  FUN_ram_00045f9c(param_2,param_2[1]);
  return;
}


// ===== FUN_ram_00045e9c @ ram:00045e9c size 256
// callers: [ram:00043fa0 (FUN_ram_00043f50)]

undefined4 FUN_ram_00045e9c(undefined4 *param_1,int param_2)

{
  undefined1 local_88 [8];
  undefined2 uStack_80;
  undefined2 local_7e;
  undefined2 uStack_7c;
  undefined2 uStack_7a;
  undefined4 uStack_78;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 local_68;
  undefined4 uStack_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  undefined4 uStack_40;
  undefined4 local_3c;
  byte bStack_32;
  undefined4 local_30;
  int local_2c;
  undefined1 uStack_28;
  undefined2 uStack_27;
  
  FUN_ram_000d0c6c(local_88,0,0x65);
  if (param_2 != 1) {
    local_7e = (undefined2)DAT_ram_000d5c8c;
    uStack_7c = (undefined2)((uint)DAT_ram_000d5c8c >> 0x10);
    uStack_78 = CONCAT13(2,CONCAT12(1,CONCAT11(0x32,(undefined1)uStack_78)));
    uStack_70._0_2_ = CONCAT11(1,(undefined1)uStack_70);
    local_68 = CONCAT22(local_68._2_2_,&bg_region);
    uStack_48 = CONCAT22(200,CONCAT11(1,(undefined1)uStack_48));
    local_44 = CONCAT22(local_44._2_2_,200);
    local_68 = CONCAT13(100,(undefined3)local_68);
    uStack_40 = CONCAT22(0xfa,(undefined2)uStack_40);
    local_3c = CONCAT22(local_3c._2_2_,0xfa);
    uStack_50 = CONCAT13(3,(undefined3)uStack_50);
    local_30 = CONCAT31(local_30._1_3_,1);
    local_30 = CONCAT13(0x78,(undefined3)local_30);
    local_2c = DAT_ram_000d5898 << 8;
    uStack_28 = (undefined1)((uint)DAT_ram_000d5898 >> 0x18);
    *param_1 = 0x15aa5;
    param_1[1] = 0x65ffff;
    param_1[2] = CONCAT22(local_7e,uStack_80);
    param_1[3] = CONCAT22(uStack_7a,uStack_7c);
    param_1[4] = uStack_78;
    param_1[5] = 2;
    param_1[6] = uStack_70;
    param_1[7] = uStack_6c;
    param_1[8] = local_68;
    param_1[9] = uStack_64;
    param_1[10] = local_60;
    param_1[0xb] = uStack_5c;
    param_1[0xc] = uStack_58;
    param_1[0xd] = uStack_54;
    param_1[0xe] = uStack_50;
    param_1[0xf] = uStack_4c;
    param_1[0x10] = uStack_48;
    param_1[0x11] = local_44;
    param_1[0x12] = uStack_40;
    param_1[0x13] = local_3c;
    param_1[0x14] = 0x16464;
    param_1[0x15] = CONCAT13(0xb8,(uint3)bStack_32 << 0x10);
    param_1[0x16] = local_30;
    param_1[0x17] = local_2c;
    param_1[0x18] = CONCAT13(0x69,CONCAT21(uStack_27,uStack_28));
    *(undefined1 *)(param_1 + 0x19) = 0;
  }
  return 0;
}


// ===== FUN_ram_00045f9c @ ram:00045f9c size 644
// callers: [ram:000442ec (FUN_ram_00043fa6), ram:00044604 (FUN_ram_000442f2)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_ram_00045f9c(undefined4 param_1,int param_2)

{
  undefined2 local_1cc;
  undefined2 local_1ca;
  undefined2 local_1c8;
  undefined2 local_1c6;
  undefined4 local_1c2;
  undefined2 local_1be;
  undefined1 auStack_1bc [5];
  undefined1 local_1b7;
  undefined2 local_1b6;
  undefined1 local_1af;
  undefined1 local_1ae;
  undefined1 local_1ad;
  undefined1 local_1ac;
  undefined1 local_1ab;
  undefined1 local_1aa;
  undefined1 local_1a9;
  undefined1 local_1a8;
  undefined1 local_1a7;
  undefined4 local_1a6;
  undefined4 local_19e;
  undefined4 local_19a;
  undefined4 local_196;
  undefined4 local_192;
  undefined4 local_18e;
  undefined4 local_18a;
  undefined4 local_186;
  undefined4 local_182;
  undefined4 local_17e;
  undefined4 local_15e;
  undefined4 local_15a;
  undefined4 local_13e;
  undefined4 local_13a;
  undefined4 local_136;
  undefined4 local_11e;
  undefined4 local_11a;
  undefined4 local_116;
  undefined4 local_fe;
  undefined4 local_ca;
  undefined4 local_be;
  undefined4 local_ba;
  undefined4 local_b6;
  undefined4 local_9e;
  undefined4 local_9a;
  undefined4 local_96;
  undefined4 local_7e;
  undefined4 local_76;
  undefined4 local_5e;
  undefined4 local_5a;
  undefined4 local_56;
  undefined4 local_52;
  undefined4 local_4e;
  undefined1 local_3e;
  undefined1 local_3d;
  undefined1 local_2b;
  undefined1 local_2a;
  undefined1 local_27;
  
  FUN_ram_000d0c6c(&local_1cc,0,0x1aa);
  local_1c2 = DAT_ram_00140e9c;
  local_1be = DAT_ram_00140ea0;
  FUN_ram_000d0c6c(auStack_1bc,0,5);
  if (param_2 != 1) {
    local_1cc = 0x5aa5;
    local_1ca = 1;
    local_1af = 1;
    local_1ae = 2;
    local_1ad = 9;
    local_1ac = 3;
    local_1ab = 4;
    local_1c8 = 0xffff;
    local_1a9 = 6;
    local_1b7 = 0x32;
    local_1a8 = 7;
    local_1b6 = 0x78;
    local_1a7 = 8;
    local_1c6 = 0x1aa;
    local_1aa = 5;
    local_1a6 = 0x1b;
    local_19e = 0x3000000;
    local_19a = 0x7000001;
    local_196 = 0xa000001;
    local_192 = 0x1000035;
    local_18e = 0x4000000;
    local_18a = 0xb000000;
    local_186 = 0xc00000b;
    local_182 = 0xf000000;
    local_17e = DAT_ram_000d4ed8;
    local_15e = DAT_ram_000d4ed8;
    local_15a = DAT_ram_000d5898;
    local_13e = DAT_ram_00140a50;
    local_13a = DAT_ram_00140a54;
    local_136 = DAT_ram_000d5898;
    local_11e = DAT_ram_00140a58;
    local_11a = DAT_ram_000d5898;
    local_116 = DAT_ram_000d5898;
    local_fe = DAT_ram_000d5898;
    local_ca = DAT_ram_000d5898;
    local_be = DAT_ram_000d5898;
    local_ba = DAT_ram_000d5c8c;
    local_b6 = DAT_ram_000d5898;
    local_9e = DAT_ram_000d4ed8;
    local_9a = _DAT_ram_00140a5c;
    local_96 = DAT_ram_00140a58;
    local_7e = DAT_ram_00140a58;
    local_76 = DAT_ram_000d5898;
    local_5e = DAT_ram_000d5898;
    local_5a = DAT_ram_000d5898;
    local_56 = DAT_ram_000d5898;
    local_52 = DAT_ram_000d5898;
    local_4e = DAT_ram_000d5898;
    local_2a = 10;
    local_3e = 5;
    local_3d = 5;
    local_2b = 100;
    local_27 = 100;
    FUN_ram_000d0b90(param_1,&local_1cc,0x1aa);
  }
  return 0;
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


// ===== FUN_ram_0008a30e @ ram:0008a30e size 126
// callers: [ram:00074b0a (FUN_ram_00074ae6), ram:0007e5b4 (FUN_ram_0007e516)]

void FUN_ram_0008a30e(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int unaff_gp;
  
  iVar1 = unaff_gp + 0x9e64;
  iVar2 = iVar1 + param_1 * 9;
  if (param_2 == 0) {
    if (*(char *)(iVar2 + 0x3d) == '\x01') {
      FUN_ram_0008a276(*(undefined1 *)(iVar2 + 0x3e));
      *(undefined1 *)(iVar2 + 0x3e) = 0;
    }
  }
  else {
    if (*(char *)(iVar2 + 0x3d) == '\0') {
      FUN_ram_0008a276(*(undefined1 *)(iVar2 + 0x3e));
      *(undefined1 *)(iVar2 + 0x3e) = 0;
    }
    else if (*(char *)(unaff_gp + 0x9fb8) == '\0') {
      *(undefined1 *)(unaff_gp + 0x9fb8) = 1;
      FUN_ram_00090210(0x405,0,400);
    }
    iVar2 = iVar1 + param_1 * 9;
    *(bool *)(iVar2 + 0x3d) = *(char *)(iVar2 + 0x3d) == '\0';
  }
  *(undefined1 *)(iVar1 + param_1 * 9 + 0x3c) = 3;
  return;
}


