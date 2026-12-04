// ===== FUN_ram_00010f9e @ ram:00010f9e size 324
// callers: [ram:000494e0 (FUN_ram_000494c2), ram:0004952c (FUN_ram_000494fc), ram:0004969a (FUN_ram_0004965a), ram:0004974a (FUN_ram_0004972e), ram:0004976c (FUN_ram_00049750), ram:000497a2 (FUN_ram_00049792), ram:000497f0 (FUN_ram_000497de), ram:00049880 (FUN_ram_00049872), ram:00051956 (FUN_ram_00051924), ram:000519d8 (FUN_ram_00051924), ram:00055178 (FUN_ram_00055154), ram:000551b2 (FUN_ram_00055154), ram:000552a0 (FUN_ram_00055290), ram:000552b8 (FUN_ram_00055290), ram:00055366 (FUN_ram_0005530c), ram:000554d4 (FUN_ram_000554a2), ram:00059f34 (FUN_ram_00059f18), ram:00059f60 (FUN_ram_00059f18), ram:00059f80 (FUN_ram_00059f18), ram:00059f8e (FUN_ram_00059f18), ram:00059f9e (FUN_ram_00059f18), ram:0005a0ba (FUN_ram_0005a098), ram:0005a1b8 (FUN_ram_0005a190), ram:0005a1e8 (FUN_ram_0005a190), ram:0005a234 (FUN_ram_0005a21a), ram:0005a260 (FUN_ram_0005a21a), ram:0005a29e (FUN_ram_0005a21a), ram:0005a378 (FUN_ram_0005a358), ram:0005a4c8 (FUN_ram_0005a4a8)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_ram_00010f9e(undefined4 param_1,undefined4 *param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int unaff_gp;
  undefined4 local_1c;
  
  setgie(0);
  dsb();
  dsb();
  if ((_DAT_ram_40007054 & 1) != 0) {
    FUN_ram_0001054e();
  }
  if (param_3 < 1) {
    uVar1 = 0xffffff06;
  }
  else {
    uVar5 = param_3 % 4;
    if (*(int *)(unaff_gp + 0x9c93) == 2) {
      uVar4 = 0x38f;
      uVar3 = 0xb;
      uVar1 = 0xeb;
    }
    else if (*(int *)(unaff_gp + 0x9c93) == 1) {
      if (*(char *)(unaff_gp + 0x9c90) == 'Q') {
        uVar4 = 0x382;
        uVar3 = 0x1f;
        uVar1 = 0x3b;
      }
      else {
        uVar4 = 0x38a;
        uVar3 = 0xf;
        uVar1 = 0xbb;
      }
    }
    else {
      uVar4 = 0x380;
      uVar3 = 0x1f;
      uVar1 = 0xb;
    }
    _DAT_ram_40007028 = 1;
    _DAT_ram_40007014 = param_1;
    FUN_ram_000101f6(uVar1,7,uVar3,uVar4,param_3 + -1);
    for (; 0 < param_3; param_3 = param_3 + -4) {
      do {
      } while ((_DAT_ram_40007024 & 1) != 0);
      if (param_3 < 4) {
        local_1c = _DAT_ram_40007000;
        _DAT_ram_40030000 = 0;
        for (uVar2 = 0; uVar2 < uVar5; uVar2 = uVar2 + 1) {
          *(undefined1 *)param_2 = *(undefined1 *)((int)&local_1c + uVar2);
          param_2 = (undefined4 *)((int)param_2 + 1);
        }
      }
      else {
        *param_2 = _DAT_ram_40007000;
        param_2 = param_2 + 1;
        _DAT_ram_40030000 = 0;
      }
    }
    _DAT_ram_40007028 = 0;
    setgie(1);
    dsb();
    uVar1 = 0;
  }
  return uVar1;
}


// ===== FUN_ram_00051924 @ ram:00051924 size 278
// callers: [ram:00051a7e (FUN_ram_00051a3a)]

undefined4 FUN_ram_00051924(void)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  int *piVar5;
  int unaff_gp;
  
  piVar5 = (int *)(unaff_gp + -0xca84);
  iVar1 = FUN_ram_0005cfc8(0x1000);
  *piVar5 = iVar1;
  if (iVar1 != 0) {
    FUN_ram_000d0c6c(iVar1,0,0x1000);
    if ((*(uint *)(unaff_gp + -0xca80) & 0xfff) == 0) {
      FUN_ram_00010f9e(*(uint *)(unaff_gp + -0xca80),*piVar5,0x1000,1);
      FUN_ram_0005cb88(5);
      FUN_ram_000114be(1,*(uint *)(unaff_gp + -0xca80) >> 0xc,1);
      FUN_ram_0005cb88(0x32);
      FUN_ram_000d0c9c(s__Write___ram_00142620);
      for (uVar4 = 0; uVar4 < *(byte *)(unaff_gp + -0xcbce); uVar4 = uVar4 + 1 & 0xff) {
        *(undefined1 *)(*piVar5 + uVar4) = *(undefined1 *)(unaff_gp + 0xed0 + uVar4);
        FUN_ram_000d0c9c(s__02x_ram_0014262c);
      }
      FUN_ram_00057e34(10);
      FUN_ram_00011160(*(undefined4 *)(unaff_gp + -0xca80),*piVar5,0x1000,1);
      FUN_ram_0005cb88(0x32);
      FUN_ram_000650ca();
      FUN_ram_00010f9e(*(undefined4 *)(unaff_gp + -0xca80),*piVar5,0x80,1);
      FUN_ram_000d0c9c(s__Read___ram_00142634);
      for (bVar3 = 0; bVar3 < *(byte *)(unaff_gp + -0xcbce); bVar3 = bVar3 + 1) {
        FUN_ram_000d0c9c(s__02x_ram_0014262c);
      }
      FUN_ram_00057e34(10);
      iVar2 = *piVar5;
      iVar1 = FUN_ram_000d0b58(iVar2,unaff_gp + 0xed0,*(undefined1 *)(unaff_gp + -0xcbce));
      if (iVar1 == 0) {
        FUN_ram_0005cfd8(iVar2);
        return 1;
      }
    }
    else {
      iVar2 = *piVar5;
    }
    FUN_ram_0005cfd8(iVar2);
  }
  return 0;
}


// ===== FUN_ram_00055290 @ ram:00055290 size 124
// callers: [ram:00055506 (FUN_ram_000554a2), ram:00055534 (FUN_ram_000554a2), ram:00055556 (FUN_ram_000554a2)]

undefined4 FUN_ram_00055290(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int unaff_gp;
  undefined1 auStack_24 [8];
  short local_1c;
  byte local_19;
  
  param_1 = param_1 + param_2 * 0x16;
  iVar1 = FUN_ram_00010f9e(param_1,auStack_24,0xc,10);
  if ((iVar1 < 0) || (iVar1 = FUN_ram_00010f9e(param_1 + 0xc,unaff_gp + -0xb624,10,10), iVar1 < 0))
  {
    return 0xfffffffd;
  }
  uVar2 = FUN_ram_0005526c(unaff_gp + -0xb624,10);
  if (local_19 == uVar2) {
    return 0;
  }
  if (local_1c == 10) {
    return 0xfffffffe;
  }
  FUN_ram_000d0ca6(s_BPBakSize_changed__erase_all_ram_00142ea4);
  uVar2 = 0x1f3000;
  do {
    uVar3 = uVar2 >> 0xc;
    uVar2 = uVar2 + 0x1000;
    FUN_ram_000114be(1,uVar3,1);
  } while (uVar2 != 0x1fb000);
  return 0xffffffff;
}


// ===== FUN_ram_0005530c @ ram:0005530c size 178
// callers: [ram:0005543c (FUN_ram_000553ca), ram:00055462 (FUN_ram_000553ca), ram:00055484 (FUN_ram_000553ca)]

uint FUN_ram_0005530c(int param_1,undefined4 param_2,int param_3)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int unaff_gp;
  undefined4 *local_40;
  char local_3c;
  char local_3b;
  char local_3a;
  char local_39;
  undefined4 uStack_38;
  undefined4 local_34;
  undefined2 local_30;
  undefined1 local_2e;
  undefined1 local_2d;
  undefined4 local_2c;
  undefined4 uStack_28;
  undefined2 local_24;
  
  local_2c = *(undefined4 *)(unaff_gp + -0xb624);
  uStack_28 = *(undefined4 *)(unaff_gp + -0xb620);
  local_24 = *(undefined2 *)(unaff_gp + -0xb61c);
  local_40 = &local_2c;
  uVar1 = FUN_ram_0005526c(&local_40,9);
  local_24 = CONCAT11(uVar1,(undefined1)local_24);
  local_2d = FUN_ram_0005526c(&local_2c,10);
  uStack_38 = 0x3142564d;
  local_30 = 10;
  local_2e = (undefined1)param_3;
  local_34 = param_2;
  if (param_3 == 0) {
    FUN_ram_00010f9e(param_1,&local_3c,4,10);
    if ((((local_3c != -1) || (local_3b != -1)) || (local_3a != -1)) || (local_39 != -1)) {
      iVar3 = 499;
      do {
        iVar4 = iVar3 + 1;
        FUN_ram_000114be(1,iVar3,1);
        iVar3 = iVar4;
      } while (iVar4 != 0x1fb);
    }
  }
  else {
    param_1 = param_1 + param_3 * 0x16;
  }
  uVar2 = FUN_ram_00011160(param_1,&uStack_38,0x16,1);
  return ~uVar2 >> 0x1f;
}


// ===== FUN_ram_000554a2 @ ram:000554a2 size 264
// callers: [ram:0004bf00 (FUN_ram_0004beae)]

void FUN_ram_000554a2(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  int unaff_gp;
  undefined1 local_29;
  undefined4 uStack_28;
  char local_24;
  char local_23;
  
  piVar7 = (int *)(unaff_gp + -0xd138);
  uStack_28 = 0;
  *piVar7 = 0x1f3000;
  FUN_ram_000d0ca6(s_Load_BP_INFO_START_ram_00142edc);
  iVar2 = FUN_ram_00055154(&uStack_28,&local_29);
  if (iVar2 == 0) {
    iVar2 = FUN_ram_00010f9e(*piVar7,&local_24,4,10);
    if ((-1 < iVar2) && ((local_24 != -1 || (local_23 != -1)))) {
      iVar2 = 499;
      do {
        iVar5 = iVar2 + 1;
        FUN_ram_000114be(1,iVar2,1);
        iVar2 = iVar5;
      } while (iVar5 != 0x1fb);
    }
  }
  else {
    iVar5 = FUN_ram_00055290(iVar2,local_29);
    if (iVar5 == 0) {
      return;
    }
    if (iVar5 == -2) {
      uVar6 = (uint)(iVar2 - *piVar7) >> 0xc;
      iVar5 = uVar6 << 0xc;
      for (; uVar6 < 8; uVar6 = uVar6 + 1) {
        iVar3 = FUN_ram_00055290(*piVar7 + iVar5,0xb9);
        iVar5 = iVar5 + 0x1000;
        if (iVar3 == 0) {
          return;
        }
      }
      for (uVar6 = 0; uVar6 < (uint)(iVar2 - *piVar7) >> 0xc; uVar6 = uVar6 + 1) {
        iVar5 = FUN_ram_00055290(*piVar7 + uVar6 * 0x1000,0xb9);
        if (iVar5 == 0) {
          return;
        }
      }
      FUN_ram_000d0ca6(s_BPBakSize_changed__erase_all_ram_00142ea4);
      uVar6 = 0x1f3000;
      do {
        uVar4 = uVar6 >> 0xc;
        uVar6 = uVar6 + 0x1000;
        FUN_ram_000114be(1,uVar4,1);
      } while (uVar6 != 0x1fb000);
    }
    FUN_ram_000d0ca6(s_Load_BP_From_Flash_Fail_ram_00142ef0);
  }
  uVar1 = DAT_ram_00142f24;
  *(undefined4 *)(unaff_gp + -0xb624) = DAT_ram_00142f20;
  *(undefined4 *)(unaff_gp + -0xb620) = uVar1;
  *(undefined1 *)(unaff_gp + -0xb61c) = DAT_ram_00142f28;
  FUN_ram_000553ca(0);
  return;
}


// ===== FUN_ram_0005a098 @ ram:0005a098 size 248
// callers: [ram:0005a946 (FUN_ram_0005a8dc)]

undefined4 FUN_ram_0005a098(undefined4 *param_1,byte param_2)

{
  int iVar1;
  uint uVar2;
  int unaff_gp;
  char local_2c;
  char local_2b;
  char local_2a;
  char local_29;
  undefined4 local_28;
  undefined1 local_24;
  undefined1 local_23;
  byte local_22;
  
  if ((*(int *)(unaff_gp + 0x9c30) != 0) || (*(char *)(unaff_gp + 0x9bb9) != '\0')) {
    return 0;
  }
  iVar1 = 0x1fd000;
  while ((((FUN_ram_00010f9e(iVar1,&local_2c,4,0), local_2c != 'M' && (local_2c == -1)) &&
          (local_2b == -1)) && ((local_2a == -1 && (local_29 == -1))))) {
    iVar1 = iVar1 + 0xb;
    if (iVar1 == 0x1fdffc) {
      uVar2 = 0x1fdff1;
LAB_ram_0005a0fa:
      FUN_ram_000d0c9c(s_Addr_write_Offset____x_ram_00144600);
      if (0x1fcfff < uVar2) {
        local_2c = 'M';
        local_2b = 0x56;
        local_2a = 0x42;
        local_29 = 0x54;
        local_28 = *param_1;
        local_24 = *(undefined1 *)(param_1 + 1);
        local_23 = *(undefined1 *)((int)param_1 + 5);
        local_22 = ~param_2;
        FUN_ram_00011160(uVar2,&local_2c,0xb,1);
        *(uint *)(unaff_gp + 0x9bac) = uVar2;
      }
      return 0;
    }
  }
  if (iVar1 == 0x1fd000) {
    FUN_ram_000d0ca6(s_flash_erase_ram_00144618);
    FUN_ram_000114be(1,0x1fd,1);
    uVar2 = 0x1fdff1;
  }
  else {
    uVar2 = iVar1 - 0xb;
  }
  goto LAB_ram_0005a0fa;
}


// ===== FUN_ram_0005a190 @ ram:0005a190 size 138
// callers: [ram:0005a962 (FUN_ram_0005a8dc)]

undefined4 FUN_ram_0005a190(undefined4 param_1,byte param_2)

{
  int iVar1;
  int unaff_gp;
  byte local_2d;
  char local_2c;
  char local_2b;
  char local_2a;
  char local_29;
  undefined1 auStack_28 [8];
  
  local_2d = 0xff;
  if ((((*(int *)(unaff_gp + 0x9c30) == 0) && (*(char *)(unaff_gp + 0x9bb9) == '\0')) &&
      (FUN_ram_00010f9e(*(undefined4 *)(unaff_gp + 0x9bac),&local_2c,4,0), local_2c == 'M')) &&
     (((local_2b == 'V' && (local_2a == 'B')) && (local_29 == 'T')))) {
    FUN_ram_00010f9e(*(int *)(unaff_gp + 0x9bac) + 4,auStack_28,6,0);
    iVar1 = FUN_ram_000d0b58(auStack_28,param_1,6);
    if (iVar1 == 0) {
      local_2d = local_2d & ~param_2;
      FUN_ram_00011160(*(int *)(unaff_gp + 0x9bac) + 10,&local_2d,1,1);
      return 1;
    }
  }
  return 0;
}


// ===== FUN_ram_0005a2ee @ ram:0005a2ee size 28
// callers: [ram:000562de (FUN_ram_00056298)]

void FUN_ram_0005a2ee(void)

{
  FUN_ram_000114be(1,0x1fd,1);
  FUN_ram_000d0ca6(s_erase_last_bt_addr_area_ram_00144654);
  return;
}


// ===== FUN_ram_0005a30a @ ram:0005a30a size 78
// callers: [ram:0005641a (FUN_ram_0005640c), ram:00056954 (FUN_ram_000566f8), ram:00056a9c (FUN_ram_00056a32)]

undefined4 FUN_ram_0005a30a(void)

{
  int iVar1;
  int iVar2;
  int unaff_gp;
  
  FUN_ram_000d0ca6(s_flash_erase__bt_record_ram_0014466c);
  FUN_ram_000114be(1,0x1fb,1);
  FUN_ram_000114be(1,0x1fc,1);
  FUN_ram_000114be(1,0x1fd,1);
  iVar2 = 0;
  do {
    iVar1 = iVar2 + unaff_gp + 0x9a9b;
    iVar2 = iVar2 + 0x1a;
    FUN_ram_000d0c6c(iVar1,0,0x1a);
  } while (iVar2 != 0xd0);
  return 1;
}


// ===== FUN_ram_0005a382 @ ram:0005a382 size 88
// callers: [ram:00056416 (FUN_ram_0005640c), ram:000599fa (FUN_ram_00059962), ram:00059b02 (FUN_ram_00059a68), ram:00059c1a (FUN_ram_00059b72)]

undefined4 FUN_ram_0005a382(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    FUN_ram_000d0ca6(s_write_error_params_is_null_ram_001446b8);
    return 0xffffffff;
  }
  FUN_ram_000114be(1,0x1ff,1);
  iVar1 = FUN_ram_00011160(0x1ff000,param_1,0x90,1);
  if (iVar1 == 0) {
    FUN_ram_000d0ca6(s_write_success_ram_001446e4);
    return 0;
  }
  FUN_ram_000d0c9c(s_write_error__d_ram_001446d4);
  return 0xfffffffe;
}


// ===== FUN_ram_0005a3da @ ram:0005a3da size 206
// callers: [ram:000597ea (FUN_ram_0005962a)]

undefined4 FUN_ram_0005a3da(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  if (param_1 == (undefined4 *)0x0) {
    FUN_ram_000d0ca6(s_write_error_params_is_null_ram_001446b8);
    return 0xffffffff;
  }
  puVar1 = (undefined4 *)FUN_ram_0005cfb0(0x90);
  if (puVar1 != (undefined4 *)0x0) {
    FUN_ram_000d0c6c(puVar1,0,0x90);
    iVar2 = FUN_ram_0005a358(puVar1);
    if ((iVar2 == -3) && (iVar2 = FUN_ram_0005a358(puVar1), iVar2 == -3)) {
      FUN_ram_000d0ca6(s_bt_data_read_error__ram_001446f4);
    }
    else {
      *puVar1 = *param_1;
      *(undefined1 *)(puVar1 + 1) = *(undefined1 *)(param_1 + 1);
      *(undefined1 *)((int)puVar1 + 5) = *(undefined1 *)((int)param_1 + 5);
      *(undefined4 *)((int)puVar1 + 6) = *(undefined4 *)((int)param_1 + 6);
      *(undefined1 *)((int)puVar1 + 10) = *(undefined1 *)((int)param_1 + 10);
      *(undefined1 *)((int)puVar1 + 0xb) = *(undefined1 *)((int)param_1 + 0xb);
      FUN_ram_000114be(1,0x1ff,1);
      iVar2 = FUN_ram_00011160(0x1ff000,puVar1,0x90,1);
      if (iVar2 == 0) {
        FUN_ram_0005cfd8(puVar1);
        FUN_ram_000d0ca6(s_write_success_ram_001446e4);
        return 0;
      }
      FUN_ram_000d0c9c(s_write_error__d_ram_001446d4);
    }
    FUN_ram_0005cfd8(puVar1);
  }
  return 0xfffffffe;
}


// ===== FUN_ram_0005a4a8 @ ram:0005a4a8 size 422
// callers: [ram:0005a706 (FUN_ram_0005a6ba)]

void FUN_ram_0005a4a8(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int unaff_gp;
  undefined1 local_78;
  undefined1 local_77;
  undefined1 local_76;
  undefined1 local_75;
  undefined1 local_74;
  undefined4 local_70;
  undefined1 local_6c;
  undefined1 local_6b;
  undefined4 local_6a;
  undefined4 uStack_66;
  undefined4 uStack_62;
  undefined4 uStack_5e;
  byte local_5a;
  
  uVar2 = param_1 + 4;
  uVar5 = 0x1fb000;
  uVar4 = 0x1fcffc - uVar2;
  do {
    if (uVar4 < uVar5) {
LAB_ram_0005a56c:
      iVar3 = uVar4 - 0x1ffcU % uVar2;
LAB_ram_0005a56e:
      FUN_ram_000d0c9c(s__________________________________ram_00144708);
      local_78 = 0x4d;
      local_77 = 0x56;
      local_76 = 0x42;
      local_75 = 0x54;
      local_74 = (undefined1)param_2;
      FUN_ram_00011160(iVar3,&local_78,5,1);
      FUN_ram_000d0c9c(s_TOTAL_NUM__d_ram_0014473c);
      iVar3 = iVar3 + 5;
      for (uVar2 = 0; (int)uVar2 < param_2; uVar2 = uVar2 + 1 & 0xff) {
        uVar4 = FUN_ram_00059e7a();
        if (uVar2 < uVar4) {
          iVar1 = unaff_gp + 0x9a94 + uVar2 * 0x1a;
          local_70 = *(uint *)(iVar1 + 7);
          local_6c = *(undefined1 *)(iVar1 + 0xb);
          local_6b = *(undefined1 *)(iVar1 + 0xc);
          local_6a = *(undefined4 *)(iVar1 + 0xe);
          uStack_66 = *(undefined4 *)(iVar1 + 0x12);
          uStack_62 = *(undefined4 *)(iVar1 + 0x16);
          uStack_5e = *(undefined4 *)(iVar1 + 0x1a);
          local_5a = *(byte *)(iVar1 + 0x1f) & 0xf | *(char *)(iVar1 + 0xd) << 7 |
                     (*(byte *)(iVar1 + 0x1e) & 7) << 4;
          if (uVar2 == param_2 - 1U) {
            FUN_ram_000d0ca6(s_Update_the_profile____ram_0014474c);
          }
          FUN_ram_00011160(iVar3,&local_70,0x3f,1);
          iVar3 = iVar3 + 0x3f;
        }
      }
      return;
    }
    FUN_ram_00010f9e(uVar5,&local_70,4,0);
    if (((((local_70 & 0xff) == 0x4d) || ((local_70 & 0xff) != 0xff)) || (local_70._1_1_ != -1)) ||
       ((local_70._2_1_ != -1 || (local_70._3_1_ != -1)))) {
      if (uVar5 != 0x1fb000) {
        iVar3 = uVar5 - uVar2;
        goto LAB_ram_0005a56e;
      }
      if (0x1fafff < uVar4) {
        FUN_ram_000114be(1,0x1fb,1);
        FUN_ram_000114be(1,0x1fc,1);
        local_70 = 0x46495250;
        FUN_ram_00011160(0x1fcffc,&local_70,4,1);
      }
      goto LAB_ram_0005a56c;
    }
    uVar5 = uVar5 + uVar2;
  } while( true );
}


// ===== FUN_ram_000496b4 @ ram:000496b4 size 42
// callers: [ram:000498ec (FUN_ram_000498a6)]

undefined4 FUN_ram_000496b4(int param_1,undefined4 param_2)

{
  int iVar1;
  
  if (0x18fff < param_1 - 0x177000U) {
    return 0xffffff0c;
  }
  iVar1 = FUN_ram_00011160(param_1,param_2,0x1000,1);
  if (iVar1 == 0) {
    return 0;
  }
  return 0xffffff0c;
}


// ===== FUN_ram_00049716 @ ram:00049716 size 24
// callers: [ram:00049a06 (FUN_ram_000499e8)]

undefined1 FUN_ram_00049716(void)

{
  undefined1 uVar1;
  int unaff_gp;
  
  uVar1 = FUN_ram_00011160(0x176000,*(undefined4 *)(*(int *)(unaff_gp + -0xcac4) + 4),
                           *(undefined2 *)(*(int *)(unaff_gp + -0xcac4) + 2),1);
  return uVar1;
}


