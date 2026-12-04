// ===== FUN_ram_00045396 @ ram:00045396 size 36
// callers: [ram:000453f6 (FUN_ram_000453d0)]

void FUN_ram_00045396(uint param_1,undefined1 param_2)

{
  undefined4 uVar1;
  int unaff_gp;
  
  if (param_1 < 10) {
    *(undefined1 *)(unaff_gp + -0x1010 + param_1 + 0x2b6) = param_2;
    uVar1 = FUN_ram_000439b6();
    *(undefined4 *)(unaff_gp + -0x1010 + param_1 * 4 + 0x8b) = uVar1;
  }
  return;
}


// ===== FUN_ram_00046bec @ ram:00046bec size 8
// callers: [ram:000420ba (FUN_ram_000420a0)]

void FUN_ram_00046bec(void)

{
  FUN_ram_000439b6();
  return;
}


// ===== FUN_ram_00043d52 @ ram:00043d52 size 12
// callers: [ram:000450ee (FUN_ram_0004509a), ram:0004516a (FUN_ram_00045102), ram:000451f6 (FUN_ram_000451e8), ram:00045222 (FUN_ram_00045210), ram:00045280 (FUN_ram_0004523c), ram:000452a2 (FUN_ram_00045288), ram:00045348 (FUN_ram_000452fc), ram:00045552 (FUN_ram_000453d0), ram:00045622 (FUN_ram_0004557e), ram:000456b2 (FUN_ram_0004557e), ram:000457d2 (FUN_ram_000457ba), ram:00045862 (FUN_ram_000457fe), ram:000458f2 (FUN_ram_0004586a), ram:00045934 (FUN_ram_0004591a), ram:00045960 (FUN_ram_0004595e), ram:00045996 (FUN_ram_00045966)]

void FUN_ram_00043d52(uint param_1)

{
  int unaff_gp;
  
  if (*(byte *)(unaff_gp + -0xd4d) != param_1) {
    *(char *)(unaff_gp + -0xd4d) = (char)param_1;
  }
  return;
}


// ===== FUN_ram_0004305e @ ram:0004305e size 90
// callers: [ram:000171f2 (FUN_ram_0001712a), ram:0004317a (FUN_ram_000430b8), ram:00045494 (FUN_ram_000453d0), ram:000458fe (FUN_ram_0004586a), ram:000471f8 (FUN_ram_000471e8), ram:00047238 (FUN_ram_0004722a), ram:0004736e (FUN_ram_00047362), ram:000473c8 (FUN_ram_000473b2), ram:0004740c (FUN_ram_000473f0), ram:0004742e (FUN_ram_00047422), ram:0004744c (FUN_ram_0004743c), ram:000475ea (FUN_ram_000475d8), ram:00047640 (FUN_ram_00047630), ram:000476f8 (FUN_ram_000476e4), ram:00047718 (FUN_ram_000476e4), ram:00047824 (FUN_ram_0004772c), ram:00047842 (FUN_ram_0004772c)]

undefined4 FUN_ram_0004305e(uint param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int unaff_gp;
  
  iVar1 = FUN_ram_000432ec();
  if ((iVar1 == 2) && ((*(uint *)(unaff_gp + -0xb918) & 1 << (param_1 & 0x1f)) == 0)) {
    uVar2 = (*(code *)(&PTR_FUN_ram_00040bbc_ram_00140b18)[param_1])
                      (param_2,param_3,1,(&PTR_FUN_ram_00040bbc_ram_00140b18)[param_1]);
  }
  else {
    uVar2 = 0;
  }
  iVar1 = FUN_ram_00055642();
  if (((iVar1 != 0) && (param_1 == 5)) && ((*(uint *)(unaff_gp + -0xb918) >> 5 & 1) == 0)) {
    uVar2 = FUN_ram_00040c10(param_2,param_3);
  }
  FUN_ram_000427f8();
  return uVar2;
}


// ===== FUN_ram_000466fe @ ram:000466fe size 82
// callers: [ram:0004548a (FUN_ram_000453d0), ram:000475f4 (FUN_ram_000475d8)]

undefined4 FUN_ram_000466fe(undefined4 param_1,undefined2 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined2 local_38;
  undefined2 local_36;
  undefined1 local_34;
  undefined1 local_33;
  undefined2 local_32;
  undefined1 auStack_30 [32];
  
  iVar1 = FUN_ram_00046fa2();
  if (iVar1 == 1) {
    return 0;
  }
  local_38 = 5;
  local_36 = 0x28;
  local_34 = (undefined1)param_1;
  local_32 = param_2;
  local_33 = FUN_ram_00045950(param_1);
  uVar2 = FUN_ram_00045944(param_1);
  FUN_ram_00058d6a(auStack_30,uVar2,0x20);
  uVar2 = FUN_ram_00015480(0,&local_38,0x28,1);
  return uVar2;
}


