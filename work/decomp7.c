// ===== FUN_ram_000420a0 @ ram:000420a0 size 52
// callers: [ram:00140b20]

undefined1 FUN_ram_000420a0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined4 local_1a;
  undefined4 local_16;
  
  local_1b = 0x47;
  local_1c = 0x12;
  local_1a = param_1;
  local_16 = FUN_ram_00046bec();
  uVar1 = FUN_ram_00015a1e(&local_1c,10,param_3);
  return uVar1;
}


// ===== FUN_ram_0004206a @ ram:0004206a size 54
// callers: [ram:00140b1c]

undefined1 FUN_ram_0004206a(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined1 local_1a [10];
  
  local_1b = 0x44;
  local_1c = 0x12;
  iVar2 = FUN_ram_000473d8();
  iVar3 = 0;
  do {
    iVar4 = iVar3 + 1;
    local_1a[iVar3] = *(undefined1 *)(iVar2 + iVar3);
    iVar3 = iVar4;
  } while (iVar4 != 10);
  uVar1 = FUN_ram_00015a1e(&local_1c,0xc,param_3);
  return uVar1;
}


// ===== FUN_ram_000420d4 @ ram:000420d4 size 76
// callers: [ram:00140b28]

undefined1 FUN_ram_000420d4(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  undefined4 in_fs0;
  undefined1 local_20;
  undefined1 local_1f;
  undefined4 local_1e;
  undefined4 local_1a;
  undefined4 local_16;
  
  local_1f = 0x48;
  local_20 = 0x12;
  local_1e = param_1;
  local_1a = FUN_ram_00043a62();
  FUN_ram_00047602(param_1,param_2);
  local_16 = fmfsr(in_fs0);
  uVar1 = FUN_ram_00015a1e(&local_20,0xe,param_3);
  return uVar1;
}


// ===== FUN_ram_00040bbc @ ram:00040bbc size 44
// callers: [ram:00140b18]

undefined1 FUN_ram_00040bbc(undefined4 param_1,undefined4 param_2)

{
  undefined1 uVar1;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined4 local_1a;
  undefined4 local_16;
  
  local_1b = 0x49;
  local_1c = 0x12;
  local_1a = param_1;
  local_16 = param_2;
  uVar1 = FUN_ram_00015a1e(&local_1c,10);
  return uVar1;
}


// ===== FUN_ram_00040c10 @ ram:00040c10 size 50
// callers: [ram:000430aa (FUN_ram_0004305e), ram:00140b2c]

undefined1 FUN_ram_00040c10(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  undefined1 local_28;
  undefined1 local_27;
  undefined4 local_26;
  undefined1 auStack_22 [18];
  
  local_27 = 0x4a;
  local_28 = 0x12;
  local_26 = param_1;
  FUN_ram_000451c4(param_1,auStack_22,0xb);
  uVar1 = FUN_ram_00015a1e(&local_28,0x16,param_3);
  return uVar1;
}


