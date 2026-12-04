// ===== FUN_00006774 @ 00006774 size 110
// callers: [00005748, 000066c8 (FUN_0000669c)]

void FUN_00006774(byte *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = FUN_00006600(*param_1);
  iVar3 = DAT_000067e4;
  if (iVar4 == 0) {
    FUN_000048fc(DAT_000067ec + (uint)*param_1 * 0x24,param_1,0x24);
    *(undefined1 *)(DAT_000067f0 + (uint)*param_1) = 1;
    return;
  }
  *(byte *)((uint)*param_1 + DAT_000067e4) = param_1[2];
  *(byte *)((uint)*param_1 + iVar3 + 0x159) = param_1[2];
  *(byte *)((uint)*param_1 + DAT_000067e8) = param_1[1];
  iVar3 = DAT_000067e4;
  iVar4 = 0;
  do {
    iVar1 = iVar4 * 4;
    iVar2 = iVar4 * 4;
    iVar4 = iVar4 + 1;
    *(undefined4 *)(iVar3 + (uint)*param_1 * 0x20 + iVar2 + 0x18) =
         *(undefined4 *)(param_1 + iVar1 + 4);
  } while (iVar4 < 8);
  *(undefined1 *)(iVar3 + 0x2c9) = 2;
  return;
}


// ===== FUN_00006a3c @ 00006a3c size 154
// callers: [00005730]

void FUN_00006a3c(float *param_1)

{
  int iVar1;
  
  iVar1 = DAT_00006ac4;
  *(float *)(DAT_00006ac4 + 4) = *param_1 * DAT_00006ac0;
  *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(param_1 + 1);
  *(undefined2 *)(iVar1 + 10) = *(undefined2 *)((int)param_1 + 6);
  FUN_00006724(param_1 + 2);
  FUN_000048fc(iVar1 + 0x18,param_1 + 5,10);
  *(undefined4 *)(iVar1 + 0x171) = *(undefined4 *)(iVar1 + 0x18);
  *(undefined4 *)(iVar1 + 0x175) = *(undefined4 *)(iVar1 + 0x1c);
  *(undefined2 *)(iVar1 + 0x179) = *(undefined2 *)(iVar1 + 0x20);
  FUN_000048fc(iVar1 + 0x24,param_1 + 8,10);
  *(undefined4 *)(iVar1 + 0x17b) = *(undefined4 *)(iVar1 + 0x24);
  *(undefined4 *)(iVar1 + 0x17f) = *(undefined4 *)(iVar1 + 0x28);
  *(undefined2 *)(iVar1 + 0x183) = *(undefined2 *)(iVar1 + 0x2c);
  FUN_000048fc(iVar1 + 0x30,param_1 + 0xb,0x140);
  *(undefined1 *)(iVar1 + 0x2e1) = 2;
  FUN_000049a4(DAT_000066f8,0x168);
  FUN_000049a4(DAT_000066fc,10);
  return;
}


// ===== FUN_00006848 @ 00006848 size 8
// callers: [00005736, 0000596a (FUN_0000595e), 00005986, 000059a2]

void FUN_00006848(undefined1 param_1)

{
  *(undefined1 *)(DAT_00006850 + 0x2e0) = param_1;
  return;
}


// ===== FUN_00006724 @ 00006724 size 74
// callers: [000057ca, 00006a5e (FUN_00006a3c)]

void FUN_00006724(int param_1)

{
  undefined1 *puVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = DAT_00006770;
  bVar2 = false;
  iVar4 = 0;
  do {
    if ((((*(char *)(param_1 + iVar4) == '\x02') &&
         (iVar5 = param_1 + iVar4, *(char *)(iVar5 + 1) == '\t')) &&
        (*(char *)(iVar5 + 2) == '\x03')) &&
       ((*(char *)(iVar5 + 3) == '\x04' && (*(char *)(iVar5 + 4) == '\x05')))) {
      bVar2 = true;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 10);
  if (bVar2) {
    iVar4 = 0;
    do {
      iVar5 = iVar3 + iVar4;
      puVar1 = (undefined1 *)(param_1 + iVar4);
      iVar4 = iVar4 + 1;
      *(undefined1 *)(iVar5 + 0xc) = *puVar1;
    } while (iVar4 < 10);
    *(undefined1 *)(iVar3 + 0x2e1) = 2;
  }
  return;
}


// ===== FUN_0000670c @ 0000670c size 20
// callers: [00005766 (FUN_00005756)]

void FUN_0000670c(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = DAT_00006720 + param_2 * 0x20 + param_3 * 4;
  *(undefined4 *)(iVar1 + 0x30) = param_1;
  *(undefined4 *)(iVar1 + 0x1a0) = param_1;
  return;
}


